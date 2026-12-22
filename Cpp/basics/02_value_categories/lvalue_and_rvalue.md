### lvalue and rvalue

**lvalue**: objects(object is a region of storage in the execution environment that can store a value. -> any type, including primitive types like `int` and `float`, as well as user-defined types like classes and structs are technically objects.) that have an identifiable, persistent memory location.

**rvalue**: typically a temporary or a value about to expire (prvalue or xvalue).
-> 임시 객체는 보통 그 full-expression (`;`) 끝에서 소멸한다. 단, `const T&` 나 `T&&` 에 바인딩하면 그 참조의 scope 까지 수명이 연장된다.
("left/right side of an assignment" is only a rule of thumb: a `const` lvalue cannot be assigned to, and `std::string("a") = "b";` compiles.)

When C++ gets an parameter, it can specify how to get one.
1. `void func(int& a)` means it will get only **lvalues** as parameters, meaning no rvalue can be passed as the parameter.
2. `void func(int&& a)` means it will get only **rvalues** as parameters, meaning no lvalue can be passed as the parameter.

Most of the times, **number 1** is true, except when `const` keyword is appended at front. so for example, `void func(const int& a)`.

```cpp
#include <iostream>
#include <string>

void func(int& a){
    std::cout << "this function was fired~!" << "\n";
}

int main(){
    func(10); // error: expects an lvalue for 1st argument.
    return 0;
}
```

위 예시와는 다르게 `const int& a` 같은식으로 매개변수를 받으면 `rvalue` 도 들어올 수 있다. 왜냐하면 `const`를 붙인다는 것은 컴파일러에게 "I am not going to modify this data" 라고 Read-Only를 선언하는 것과 같기 때문이다. 컴파일러는 원래라면 즉시 소멸시켜야 할 그 임시 값을 위해 메모리 한 칸에 임시 공간을 마련 하고, 그 방의 주소를 함수가 끝날 때까지 유지시켜 준다.

결국은 성능 때문인데, C++ 설계짜들은 "값을 수정하지 않을 거라면, 굳이 임시 객체를 무겁게 복사하지 말고 참조만 쓱 당겨서 쓰게 해주자" 라고 판단한거임.

**Number 2** still holds with `std::move()`: `std::move(x)` is itself an rvalue (an xvalue), so it can bind to `int&&`. The variable `x` on its own is still an lvalue.

```cpp
std::vector<double> large_data = loadMarketData();
// Case A: Copy(Slow)
// std::vector<double> target = large_data;
// -> copies the entire data one by one. memory is wasted.

// Case B: Move (Fast)
std::vector<double> target = std::move(large_data);
// now, target is the new owner of this data.
// now target holds the start address of the object in the heap.
// large_data's size is now 0.
```

C++14 부터 move 의 definition 
```cpp
template< class T >
constexpr std::remove_reference_t<T>&& move(T && t) noexcept;
```
1. `T&& t` gate
`T &&` 는 우측값만 받는 게 아니고, Forwarding Reference 라는 universal 입구임.
parameter 로 어떤 종류의 값이 들어오는지에 따라 T의 타입 추론이 다르게 되면서 정해진 룰셋에 따라 결국 원래의 참조값을 유지해줌.

    e.g.) if the parameter was lvalue(`int x = 10;`) `T` becomes `int&` and `int&` +`&&` is lvalue 

    e.g.) if the parameter was rvalue(`10`) `T` becomes `int` and `int` + `&&` is rvalue.

2. `std::remove_reference_t<T>`

    이거는 `std::move` 의 심장과도 같음. 만약 우리가 `int x = 10` 같은 거를 넘겼다고 치면, `T`는 `int&`가 됨. 우리의 목표(move의 목표는) 이 친구를 우측값으로 바꾸는거니까 컴파일러한테 이렇게 명령하는거임. "야, `T`에 `&`든 `&&`든 뭐가 붙어있든 간에 일단 다 떼어버려! 순수한 알맹이 타입만 남겨!"

    e.g.) `remove_reference_t<int&>` -> `int`

    e.g.) `remove_reference_t<int&&>` -> `int`

3. `&&` 우측값 강제 casting.

    2번에서 reference 껍데기가 다 벗겨진 순수한 `int` 알맹이가 나왔으면, 그 위로 `&&`를 붙여주는거임.


| 호출 형태 (Argument) | `void f(int&)` | `void f(const int&)` | `void f(int&&)` | **최종 선택 (Best Match)** |
| :--- | :---: | :---: | :---: | :--- |
| **`int x = 10; f(x);`** (Lvalue) | **1순위** | 2순위 | 호출 불가 | **`f(int&)`** |
| **`f(10);`** (Rvalue) | 호출 불가 | 2순위 | **1순위** | **`f(int&&)`** |
| **`const int y = 20; f(y);`** | 호출 불가 | **1순위** | 호출 불가 | **`f(const int&)`** |
| **`f(std::move(x));`** | 호출 불가 | 2순위 | **1순위** | **`f(int&&)`** |

| Feature | `int* ptr = new int[1000];` (Raw Pointer) | `std::vector<int> v(1000);` (Object/RAII) |
| :--- | :--- | :--- |
| **Stack Occupancy** | Exactly **8 bytes** (Stores only the memory address) | Typically **24-32 bytes** (Address + Size + Capacity) |
| **Ownership** | **None.** It is just a signpost pointing to a location. | **Strong.** It acts as the owner/manager of the allocated memory. |
| **Auto Cleanup** | **No.** Manual `delete[]` is required, or it causes a **Memory Leak**. | **Yes.** The **Destructor** automatically frees memory when it goes out of scope. |
| **Copy Behavior** | **Shallow Copy.** Only the address is copied, leading to potential "Double Free" errors. | **Deep Copy.** The entire data is duplicated. Supports **Move Semantics** for efficiency. |
| **Safety** | High risk of memory leaks and dangling pointers. | High safety through automated lifecycle management. |

---

#### move example

```cpp
#include <iostream>
#include <vector>
#include <utility> // need this for std::move

class DataManager{
public:
    void processData(std::vector<double>&& data){
        std::cout << "=== Inside processData (RValue version) ---" << std::endl;

        my_storage = std::move(data);
        std::cout << "Data moved to storage. Size: " << my_storage.size() << std::endl;
    }

private:
    std::vector<double> my_storage;
};

int main(){
    std::vector<double> large_lvalue(100000, 1.23);
    std::cout << "Original lvalue size: " << large_lvalue.size() << std::endl;

    DataManager manager;

    manager.processData(std::move(large_lvalue));

    std::cout << "--- After Move ---" << std::endl;
    std::cout << "Original lvalue size: " << large_lvalue.size() << std::endl;

    return 0;
}

// Original lvalue size: 100000
// === Inside processData (RValue version) ---
// Data moved to storage. Size: 100000
// --- After Move ---
// Original lvalue size: 0
```

### `move` 에 대하여 
`std::move(x)` 의 결과는 xvalue 이므로 rvalue 로 취급된다. 객체는 같은 메모리에 그대로 있다.
(The object does not move; only the value category of the expression changes.)

More specifically, 
"In C++, value categories are about two properties: does the expression have **identity**, and can it be **moved from**? A **prvalue** (e.g. `10`, a returned temporary) has no identity. An **xvalue** (the result of `std::move(x)`) has identity but may be moved from. Both are rvalues. `std::move(x)` moves nothing by itself; it only **casts** `x` to an xvalue.

The object stays at the same **memory address**. What changes is which overload is chosen: `T&&` (move constructor / move assignment) can now bind to it."

**another example of `move`**
```cpp
#include <iostream>
#include <cstdint>
#include <cstring>
#include <utility> // std::move 사용을 위해 명시적으로 포함

class String {
public:
    String() : m_Data(nullptr), m_Size(0) {} // 기본 생성자에서 멤버 변수 안전하게 초기화

    String(const char* string) {
        printf("Created!\n");
        m_Size = strlen(string); // \0 제오하고 진짜 글자 수만 셈.
        
        // ⭕ 수정 1: C스타일 문자열은 끝에 널 문자('\0')가 필요하므로 m_Size + 1 크기로 할당
        m_Data = new char[m_Size + 1]; 
        memcpy(m_Data, string, m_Size);
        m_Data[m_Size] = '\0'; // 맨 끝에 널 문자 명시적으로 삽입
    }
    
    // 이동 생성자 (Move Constructor)
    String(String&& other) noexcept {
        printf("Moved!\n");
        m_Size = other.m_Size;
        m_Data = other.m_Data; // 원본의 주소값을 쏙 뺏어옴
        
        // 원본 빈 껍데기로 만들기
        other.m_Size = 0;
        other.m_Data = nullptr;
    }
    
    // 복사 생성자 (Copy Constructor)
    String(const String& other) {
        printf("Copied!\n");
        m_Size = other.m_Size;
        
        // ⭕ 수정 1 반영: 복사할 때도 안전하게 m_Size + 1 크기로 힙 할당
        m_Data = new char[m_Size + 1]; 
        if (other.m_Data) memcpy(m_Data, other.m_Data, m_Size); // moved-from 객체는 nullptr
        m_Data[m_Size] = '\0';
    }
    
    void Print() const { // 읽기 전용 함수이므로 const 추가
        // 0번 주소가 들어오는 nullptr 데레퍼런스 방지 안전장치
        if (!m_Data) {
            printf("[Empty String]\n");
            return;
        }

        for (uint32_t i = 0; i < m_Size; ++i) {
            printf("%c", m_Data[i]);
        }
        printf("\n");
    }
    
    ~String() {
        printf("deleted!\n");
        // ⭕ 수정 2: new[] 배열로 할당한 메모리는 반드시 delete[] 로 해제해야 합니다!
        // (C++에서 delete에 nullptr을 넣는 것은 안전하므로 별도의 if문 체크는 필요 없습니다.)
        delete[] m_Data; 
    }

private:
    char* m_Data = nullptr; // 선언과 동시에 nullptr 초기화 습관화
    uint32_t m_Size = 0;
};

class Entity {
public:
    // 인자 값을 그대로 복사하는 경우
    Entity(const String& name)
        : m_Name(name) {}
    
    // 인자 값이 임시 객체(rvalue)여서 이사를 보내는 경우
    Entity(String&& name) 
        : m_Name(std::move(name)) {} // name 자체는 lvalue이므로 다시 std::move로 묶어서 이동 생성자 호출 유도
        
    void PrintName() const { // const 추가
        m_Name.Print();
    }

private:
    String m_Name;
};

int main() {
    Entity entity("Cherno");
    entity.PrintName();
    
    std::cin.get();
    return 0;
}
```

---

## Move와 copy elision

### 1) 왜 필요한가

컨테이너를 직접 만들거나 저지연 코드를 읽으려면, **지금 이 줄에서 복사가 일어나는지, 이동이 일어나는지, 아무것도 안 일어나는지** 바로 말할 수 있어야 한다.

### 2) 따라 치기: 호출을 눈으로 보는 `Tracer`

```cpp
#include <cstdio>
#include <utility>

struct Tracer {
    Tracer() { std::puts("default ctor"); }
    ~Tracer() { std::puts("dtor"); }
    Tracer(const Tracer&) { std::puts("copy ctor"); }
    Tracer(Tracer&&) noexcept { std::puts("move ctor"); }
    Tracer& operator=(const Tracer&) { std::puts("copy assign"); return *this; }
    Tracer& operator=(Tracer&&) noexcept { std::puts("move assign"); return *this; }
};

int main() {
    Tracer a;
    Tracer b = a;              // copy ctor
    Tracer c = std::move(a);   // move ctor
    b = c;                     // copy assign
    b = std::move(c);          // move assign

    const Tracer d;
    Tracer e = std::move(d);   // copy ctor! const rvalue 는 Tracer&& 에 바인딩 못 함
}
```

`Tracer b = a;` 는 `=` 가 있어도 대입이 아니라 **생성**이다.

### 3) 따라 치기: 함수에서 값 반환

위의 `Tracer` 를 그대로 두고 `main` 을 바꾼다.

```cpp
Tracer make_prvalue() {
    return Tracer{};           // C++17: 복사·이동 없음이 보장됨
}

Tracer make_named() {
    Tracer t;
    return t;                  // NRVO: 보통 생략되지만 보장은 아님. 생략 안 되면 move
}

Tracer make_bad() {
    Tracer t;
    return std::move(t);       // NRVO 를 막아서 move ctor 가 반드시 한 번 호출됨
}

int main() {
    std::puts("--- prvalue");  Tracer a = make_prvalue();
    std::puts("--- named");    Tracer b = make_named();
    std::puts("--- bad");      Tracer c = make_bad();
}
```

| 형태 | 일어나는 일 |
|---|---|
| `return T{};` | 호출한 쪽 자리에 바로 생성 (C++17 보장) |
| `return local;` | NRVO 또는 move. `std::move` 를 쓰지 않는다 |
| `return std::move(local);` | 항상 move. 손해 |
| `return member_;` | copy (지역 변수가 아니므로 자동 move 없음) |

### 4) 따라 치기: 특수 멤버 함수가 언제 사라지는가

```cpp
#include <type_traits>
#include <string>

struct Zero { std::string s; };                  // Rule of 0: 전부 자동 생성

struct OnlyDtor {
    std::string s;
    ~OnlyDtor() {}                               // 소멸자를 선언하면 암시적 move 가 생성되지 않음
};

static_assert(std::is_nothrow_move_constructible_v<Zero>);
static_assert(std::is_move_constructible_v<OnlyDtor>);          // 가능해 보이지만
static_assert(!std::is_nothrow_move_constructible_v<OnlyDtor>); // 실제로는 copy ctor 가 선택됨

int main() {}
```

- **Rule of 0**: 자원을 직접 소유하지 않으면 아무것도 선언하지 않는다.
- **Rule of 5**: 소멸자, copy ctor, copy assign, move ctor, move assign 중 하나를 직접 써야 한다면 다섯 개를 모두 정한다.

### 5) 따라 치기: `noexcept` 가 없으면 `vector` 는 복사한다

```cpp
#include <cstdio>
#include <vector>

struct Item {
    Item() = default;
    Item(const Item&) { std::puts("copy"); }
    Item(Item&&) { std::puts("move"); }          // 다 치고 나서 noexcept 를 붙여 본다
};

int main() {
    std::vector<Item> v;
    v.reserve(2);
    v.emplace_back();
    v.emplace_back();
    std::puts("--- reallocate");
    v.emplace_back();                            // 지금은 copy 2번, noexcept 를 붙이면 move 2번
}
```

재할당 도중에 move 가 예외를 던지면 원본이 이미 망가져서 되돌릴 수 없다. 그래서 move 가 `noexcept` 가 아니고 복사가 가능하면 `vector` 는 복사를 고른다 (`std::move_if_noexcept`).

### 6) 일부러 깨뜨려 보기

1. 3번 코드를 `-fno-elide-constructors` 로 빌드해서 출력이 어디서 달라지는지 본다. `make_prvalue` 는 왜 그대로인가?
2. `Tracer` 의 move ctor 를 지우면(`= delete` 가 아니라 선언 자체를 삭제) 2번 코드의 `std::move(a)` 는 무엇을 호출하는가?
3. 이번에는 `Tracer(Tracer&&) = delete;` 로 바꾼다. 위와 왜 다른가?

### 7) 면접 꼬리 질문

- `std::move` 는 런타임에 무슨 일을 하는가?
- moved-from 객체에 해도 되는 연산은 무엇인가?
- `const T` 객체를 `std::move` 하면 왜 복사되는가?
- RVO 와 NRVO 의 차이는? 어느 쪽이 보장되는가?
- move ctor 에 `noexcept` 를 왜 붙이는가?
- 이름 있는 `T&&` 매개변수는 lvalue 인가 rvalue 인가?

### 8) 최종 과제

`vector<T>` 구현. 요구사항은 [RAII.md](../05_raii_and_pointer_pitfalls/RAII.md) 맨 아래에 있다. 예외 안전성까지 읽고 시작한다.
