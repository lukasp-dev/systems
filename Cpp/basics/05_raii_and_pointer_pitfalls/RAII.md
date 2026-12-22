# RAII

### Resource Acquisition Is Initialization
C++ 의 창시자인 Bjarne Stroustrup이 고안한 핵심 프로그래밍 디자인 패턴, 자원(Resource)의 수명을 객체(Object)의 수명과 일치시키는 기법. 

### 1. 자원의 획득은 생성자에서 이루어진다.
### 2. 자원의 해제는 소멸자에서 이루어진다.

``` cpp
#include <iostream>

class Collection{
    public:
        Collection(){
            data = new int[10];
        }

        ~ Collection(){
            delete[] data;
        }

        // raw pointer 를 소유하므로 복사 금지 (안 하면 double delete)
        Collection(const Collection&) = delete;
        Collection& operator=(const Collection&) = delete;

        int& operator[] (size_t index) {
            return data[index];
        }

        const int& operator[] (size_t index) const {
            return data[index];
        }

    private:
        int* data;
};

// 데이터를 읽기만 하는 함수
void printFirstElement(const Collection& c){
    //  const 버전이 compiler 에 의해 자동으로 호출됨
    std::cout << "The first element: " << c[0] << "\n";
}

int main() {
    Collection my_collection;

    my_collection[0] = 7;
    my_collection[1] = 99;
    
    printFirstElement(my_collection);
    
    return 0;
}
```


C++ reference 예시 코드
```cpp
std::mutex m;

void bad() 
{
    m.lock();             // acquire the mutex
    f();                  // if f() throws an exception, the mutex is never released
    if (!everything_ok())
        return;           // early return, the mutex is never released
    m.unlock();           // if bad() reaches this statement, the mutex is released
}

void good()
{
    std::lock_guard<std::mutex> lk(m); // RAII class: mutex acquisition is initialization
    f();                               // if f() throws an exception, the mutex is released
    if (!everything_ok())
        return;                        // early return, the mutex is released
}                                      // if good() returns normally, the mutex is released
```

---

## 예외 안전성

### 1) 왜 필요한가

어느 줄에서 예외가 나가도 **자원이 새지 않고 객체가 망가지지 않아야** 한다. 컨테이너를 직접 만들 때 가장 많이 틀리는 부분이다.

| 보장 수준 | 뜻 |
|---|---|
| no-throw | 예외를 던지지 않는다 (소멸자, `swap`, move) |
| strong | 실패하면 호출 전 상태 그대로 |
| basic | 상태는 바뀔 수 있지만 누수 없고 불변식은 유지 |
| 없음 | 누수나 손상 가능. 버그다 |

### 2) 따라 치기: 생성자에서 예외가 나가면

```cpp
#include <cstdio>
#include <stdexcept>

struct Member {
    const char* name;
    Member(const char* n) : name(n) { std::printf("ctor %s\n", name); }
    ~Member() { std::printf("dtor %s\n", name); }
};

struct Widget {
    Member a{"a"};
    Member b{"b"};
    Widget() { throw std::runtime_error("fail"); }
    ~Widget() { std::puts("~Widget"); }   // 호출되지 않는다
};

int main() {
    try { Widget w; }
    catch (const std::exception& e) { std::puts(e.what()); }
}
```

생성이 끝나지 않은 객체의 소멸자는 불리지 않는다. 이미 생성된 멤버만 **역순으로** 소멸한다. 그래서 생성자 안에서 `new` 를 두 번 직접 하면 첫 번째가 샌다. 멤버를 `std::unique_ptr` 나 컨테이너로 두면 해결된다.

### 3) 따라 치기: strong guarantee 와 copy-and-swap

```cpp
#include <algorithm>
#include <cstddef>
#include <utility>

class Buffer {
public:
    explicit Buffer(std::size_t n) : size_(n), data_(new int[n]{}) {}
    ~Buffer() { delete[] data_; }

    Buffer(const Buffer& other) : size_(other.size_), data_(new int[other.size_]) {
        std::copy(other.data_, other.data_ + size_, data_);
    }
    Buffer(Buffer&& other) noexcept
        : size_(std::exchange(other.size_, 0)),
          data_(std::exchange(other.data_, nullptr)) {}

    // 값으로 받는다: 복사나 이동은 여기서 끝나고, 실패해도 *this 는 그대로
    Buffer& operator=(Buffer other) noexcept {
        swap(other);
        return *this;                     // 옛 자원은 other 의 소멸자가 해제
    }

    void swap(Buffer& other) noexcept {
        std::swap(size_, other.size_);
        std::swap(data_, other.data_);
    }

private:
    std::size_t size_;
    int* data_;
};

int main() {
    Buffer a(10), b(20);
    a = b;
    a = std::move(b);
    a = a;                                // 자기 대입도 안전
}
```

`delete[] data_;` 를 먼저 하고 `new` 를 하는 대입 연산자는, `new` 가 던지면 `data_` 가 해제된 메모리를 가리킨 채 남는다.

### 4) 따라 치기: 메모리 할당과 객체 생성 분리

`vector` 는 `capacity` 만큼 메모리를 잡되, 객체는 `size` 개만 만든다. `new T[n]` 으로는 이게 안 된다.

```cpp
#include <cstddef>
#include <memory>
#include <new>
#include <string>

int main() {
    // 1. 메모리만 확보 (생성자 호출 없음)
    void* raw = ::operator new(sizeof(std::string) * 4, std::align_val_t{alignof(std::string)});
    auto* p = static_cast<std::string*>(raw);

    // 2. 필요한 칸에만 객체 생성
    std::construct_at(p + 0, "hello");
    std::construct_at(p + 1, "world");

    // 3. 만든 것만 소멸
    std::destroy_at(p + 1);
    std::destroy_at(p + 0);

    // 4. 메모리 해제
    ::operator delete(raw, std::align_val_t{alignof(std::string)});
}
```

### 5) 따라 치기: 중간에 실패하면 되돌리기

```cpp
#include <cstddef>
#include <memory>

template <class T>
void copy_construct_all(const T* src, std::size_t n, T* dst) {
    std::size_t done = 0;
    try {
        for (; done < n; ++done)
            std::construct_at(dst + done, src[done]);
    } catch (...) {
        std::destroy_n(dst, done);        // 이미 만든 것만 소멸
        throw;                            // 예외는 그대로 다시 던짐
    }
}

int main() {}
```

표준 라이브러리의 `std::uninitialized_copy_n` 이 같은 일을 한다. 한 번은 직접 쳐 본다.

### 6) 일부러 깨뜨려 보기

1. 2번에서 `Member a`, `b` 를 `new Member` 로 만든 raw pointer 로 바꾸고 어떤 `dtor` 가 안 찍히는지 본다.
2. 3번의 copy ctor 를 `Buffer(const Buffer&) = default;` 로 바꾸고 `a = b;` 를 실행한다. AddressSanitizer 가 무엇이라고 하는가?
3. 4번에서 `std::destroy_at` 두 줄을 지운다. 긴 문자열을 넣었을 때 무엇이 새는가?

### 7) 면접 꼬리 질문

- 네 가지 예외 보장 수준을 설명하라.
- 소멸자에서 예외를 던지면 왜 안 되는가?
- copy-and-swap 의 장점과 비용은? (항상 새로 할당한다)
- `std::vector::push_back` 은 어떤 보장을 주는가?
- `noexcept` 함수에서 예외가 나가면 어떻게 되는가?

### 8) 최종 과제: `vector<T>`

파일: `05_raii_and_pointer_pitfalls/practice/vector.cpp`. 노트를 덮고 짠다.

- `size`, `capacity`, `operator[]` (const 포함), `begin`, `end`
- `push_back(const T&)`, `push_back(T&&)`, `pop_back`, `clear`, `reserve`
- 소멸자, copy ctor, move ctor, copy/move 대입
- `new T[]` 를 쓰지 않는다
- 재할당할 때 `std::move_if_noexcept` 를 쓴다
- `v.push_back(v[0]);` 이 재할당 중에도 동작해야 한다
- 복사 생성자가 3번째에 예외를 던지는 타입으로 `push_back` 의 strong guarantee 를 확인한다
