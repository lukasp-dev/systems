# C++17 · Value Categories & Move Semantics

**Day 02**　왜 `Tracer b(r);`에서 Copy Constructor가 호출될까?

`r`의 Declared Type은 `Tracer&&`지만, Argument로 쓴 이름 `r`은 lvalue다. 먼저 **어느 Object를 가리키는지**, 다음으로 **어떤 Expression을 전달했는지** 확인하자.

[학습 로드맵](../ROADMAP.md) · [선수 지식 · Object Lifetime](../05_raii_and_pointer_pitfalls/object_lifetime.md) · [직접 실습](../05_raii_and_pointer_pitfalls/practice/move_semantics.cpp)

| 학습 순서                            | 스스로 설명할 질문                         |
| -------------------------------- | ---------------------------------- |
| [Objects and Expressions](#objects-and-expressions)              | 같은 Object를 가리키는 두 Expression이 왜 다른 Constructor를 고를까?    |
| [Reference Binding](#reference-binding)                | `const`가 붙으면 어떤 후보가 사라질까?          |
| [Move Semantics and Ownership](#move-semantics-and-ownership)              | Reference를 연결한 뒤 실제 자원은 언제 이동할까?          |
| [면접 연습](#면접-연습)                  | 이름이 있는 rvalue reference를 어떻게 설명할까? |
| [Day 03 예습](#move-semantics-and-copy-elision) | 직접 생성과 NRVO는 무엇이 다를까?              |

## Objects and Expressions

### 같은 Object를 가리키는 두 이름

```cpp
Tracer a;
Tracer&& r = std::move(a);
Tracer b(r);
```

**`Tracer b(r);`은 `a`를 복사해서 새 Object `b`를 만든다.** `Tracer a;`에서 `Tracer`는 타입이고 `a`는 Object의 이름이다. `r`은 그 Object에 붙인 별명이다.

![r은 a의 별명이다. a로부터 b를 복사 생성하고 c를 이동 생성한다.](tracer_identity_en.png)

[두 장의 Excalidraw 원본](value_categories.excalidraw) · [Tracer 실습](../05_raii_and_pointer_pitfalls/practice/move_semantics.cpp)

> [!TIP]
> **주소를 비교해 보자.** `&a == &r`은 참이다. `r`은 `a`의 별명이다. 반면 `&a == &b`는 거짓이다. Copy Constructor가 만든 `b`는 별개의 Object다.

**어떤 Constructor를 부르는가?** 괄호 안의 식을 본다. 아래 표는 각 행에서 두 코드 중 하나를 선택했을 때의 결과다.

| 원래 코드                     | r 대신 a를 쓴 코드              | 선택되는 Constructor                                |
| ------------------------- | ------------------------- | --------------------------------------- |
| `Tracer b(r);`            | `Tracer b(a);`            | `Tracer(const Tracer&)` → Copy Constructor |
| `Tracer c(std::move(r));` | `Tracer c(std::move(a));` | `Tracer(Tracer&&)` → Move Constructor     |

실습용 Tracer는 복사와 이동을 할 때 카운터만 올린다. 이동한 뒤에도 a의 수명은 계속되고 r은 여전히 a를 가리킨다.

### 같은 Object를 가리키는 두 Expression

![lvalue, xvalue, prvalue의 관계와 각 줄의 Default Constructor, Copy Constructor, Move Constructor 호출 횟수](value_categories_en.png)

> [!IMPORTANT]
> **Value Category는 Expression의 성질이다.** `r`의 Declared Type은 `Tracer&&`지만, 이름 `r`은 lvalue이고 `std::move(r)`는 xvalue다.


파란 괄호(glvalue)는 어느 Object를 가리키는지 알 수 있는 두 범주를 묶는다. 보라색 괄호(rvalue)는 이 예에서 `Tracer&&`에 바인딩할 수 있는 두 범주를 묶는다. `std::move(r)`는 `a`를 가리키면서 Move 후보로 쓰이므로 두 그룹이 겹치는 **xvalue**다.

| Value Category                        | 이 예제에서 일어나는 일                                        |
| -------------------------------- | ---------------------------------------------------- |
| **`r` is an lvalue.**            | `Tracer b(r);`는 `a`를 복사해 `b`를 만든다.                   |
| **`std::move(r)` is an xvalue.** | `Tracer c(std::move(r));`는 같은 `a`를 Argument로 Move Constructor를 호출한다. |
| **`Tracer{}` is a prvalue.**     | C++17에서 `Tracer d = Tracer{};`는 `d`를 직접 생성한다.        |

다른 예로 `int x = 10;`에서 `x`는 lvalue, `std::move(x)`는 xvalue, `x + 10`은 prvalue다.

### 실습 1 · Constructor 호출 예측

그림을 가리고 각 줄에서 Default Constructor, Copy Constructor, Move Constructor가 몇 번 호출될지 적어 보자. 아래는 그림과 맞춘 별도 예시다. 실습 파일의 변수 이름과 다를 수 있으니 **괄호 안의 Argument**를 기준으로 비교하자.

아래 코드를 실습 파일의 `main`에 넣어 본다. 파일에 정의된 `Tracer`는 Copy Constructor와 Move Constructor가 호출될 때마다 각각 카운터를 올린다.

```cpp
Tracer a;
Tracer&& r = std::move(a); // Alias only. No constructor call.
Tracer b(r);               // Copy
Tracer c(std::move(r));    // Move
Tracer d = Tracer{};       // Direct construction in C++17
std::printf("copies = %d, moves = %d\n", Tracer::copies, Tracer::moves);
```

<details>
<summary>예측 확인 · 줄별 호출과 최종 누계</summary>

1. **선언**에서 `Tracer&&`는 r의 타입을 나타낸다. r은 a를 가리키는 별명이다.
2. **사용**할 때 이름 `r`은 lvalue다. 따라서 `Tracer(const Tracer&)`가 선택된다.
3. `std::move(r)`는 같은 a를 가리키는 xvalue다. 이 식으로 c를 초기화할 때 `Tracer(Tracer&&)`가 선택된다. `std::move` 자체는 자원을 옮기지 않는다.
4. C++17에서 같은 타입의 prvalue로 d를 초기화하면 d를 직접 생성한다. 이 줄에서 Default Constructor는 1번, Copy Constructor와 Move Constructor는 각각 0번 호출된다. 세 줄의 누적 출력은 `copies = 1, moves = 1`이다.

</details>

<details>
<summary>확인 문제 · Tracer&& r = std::move(a); 바로 다음에 Tracer e(std::move(a));를 실행하면 Copy와 Move는 각각 몇 번일까?</summary>

Copy 0회, Move 1회다. 첫 줄은 Reference만 연결한다. 두 번째 줄에서 e를 만들 때 Move Constructor가 한 번 호출된다.

</details>

**복습** — `int&& b = 20;`에서 `20`은 prvalue, 이름 `b`는 lvalue, `std::move(b)`는 xvalue다. Temporary Object의 수명은 Reference를 초기화하는 방식에 따라 달라진다. [Object Lifetime 노트](../05_raii_and_pointer_pitfalls/object_lifetime.md)에서 직접 바인딩과 함수 반환을 비교해 보자.

## Reference Binding

### 왜 `std::move(x)`를 `int&&`로 받을 수 있을까?

`int x = 10;`에서 `x`는 lvalue다. `std::move(x)`는 같은 Object를 가리키는 xvalue이고, xvalue는 rvalue에 속한다.

> [!NOTE]
> **`std::move(x)`는 xvalue**이므로 **`int&&`에 바인딩할 수 있다.**

아래 표는 세 Overload가 모두 선언되어 있을 때의 결과다. `const int y = 20;`도 함께 가정한다.

| 호출 형태 (Argument)                 | `void f(int&)` | `void f(const int&)` | `void f(int&&)` | **최종 선택 (Best Match)** |
| :------------------------------- | :------------: | :------------------: | :-------------: | :--------------------- |
| **`int x = 10; f(x);`** (Lvalue) |     **1순위**    |          2순위         |      호출 불가      | **`f(int&)`**          |
| **`f(10);`** (Rvalue)            |      호출 불가     |          2순위         |     **1순위**     | **`f(int&&)`**         |
| **`const int y = 20; f(y);`**    |      호출 불가     |        **1순위**       |      호출 불가      | **`f(const int&)`**    |
| **`f(std::move(x));`**           |      호출 불가     |          2순위         |     **1순위**     | **`f(int&&)`**         |

### 의도적으로 컴파일에 실패하는 예제

아래에는 `func(int&)` 하나만 있다. 호출을 고치려면 Argument 변경과 Parameter Type 변경을 각각 생각해 보자.

```cpp
#include <iostream>
#include <string>

void func(int& a){
    std::cout << "this function was fired!" << "\n";
}

int main(){
    func(10); // error: expects an lvalue for 1st argument.
    return 0;
}
```

<details>
<summary>왜 func(10)은 실패할까?</summary>

`10`은 prvalue다. 수정 가능한 `int&`에는 바인딩할 수 없다. `int x = 10;`을 선언한 뒤 `func(x);`를 호출하거나, 읽기만 한다면 Parameter를 `const int&`로 바꿀 수 있다. 함수의 Reference Parameter에 바인딩된 Temporary Object는 호출을 포함하는 Full-Expression이 끝날 때까지 살아 있다.

</details>

### 실습 2 · const 하나만 바꾸기

> [!WARNING]
> **Copy Constructor와 Move Constructor가 모두 있다.** `std::move(source)`를 어느 Parameter에 바인딩할 수 있는지 살펴보자.

같은 `Tracer` 정의로 다음 두 줄을 읽어 보자. `std::move`를 썼는데도 Move Constructor가 선택되지 않을 수 있을까?

```cpp
const Tracer source{};
Tracer target(std::move(source));
```

<details>
<summary>정답과 이유</summary>

**Copy Constructor**가 호출된다. `std::move`는 **`const`를 보존한다.**

`std::move(source)`는 `const Tracer` 타입의 xvalue다. `Tracer&&`로 받을 수 없지만 `const Tracer&`로는 받을 수 있다.

</details>

### 실습 3 · Ref-Qualified Member Functions

[실습 파일](../05_raii_and_pointer_pitfalls/practice/move_semantics.cpp)의 `Tracer`에 `void inspect() &`와 `void inspect() &&`를 직접 추가하자. 각각 다른 문구를 출력하게 만들고, 아래 호출의 결과를 먼저 예상해 보자.

```cpp
r.inspect();
std::move(r).inspect();
Tracer{}.inspect();
```

<details>
<summary>어느 Overload가 선택될까?</summary>

순서대로 `&`, `&&`, `&&`다. 함수 이름 앞에 있는 Object Expression을 본다. `r`은 lvalue이고, `std::move(r)`와 `Tracer{}`는 rvalue다.

</details>

## Move Semantics and Ownership

### std::move가 반환하는 타입

다음은 C++14부터 사용하는 함수 선언 형태다.

```cpp
template< class T >
constexpr std::remove_reference_t<T>&& move(T && t) noexcept;
```

> [!IMPORTANT]
> **`T&&`가 항상 Forwarding Reference인 것은 아니다.** 위 함수에서는 `T`가 Argument에서 추론된다. 반면 `Tracer(Tracer&&)`의 Parameter Type은 이미 정해져 있어 Rvalue Reference로만 동작한다.

| Argument   | 추론된 T        | Parameter after Reference Collapsing | Return Type         |
| ---- | ------------ | ------------ | ------------- |
| `x`  | `int&`       | `int&`       | `int&&`       |
| `10` | `int`        | `int&&`      | `int&&`       |
| `y`  | `const int&` | `const int&` | `const int&&` |

`std::remove_reference_t<T>`가 Reference를 제거한 뒤 `&&`를 붙인다. `const`는 남는다. 이 변환 자체는 메모리를 옮기지 않는다.

### vector를 복사할 때와 이동할 때

```cpp
std::vector<double> large_data = loadMarketData();
// Case A: Copy(Slow)
// std::vector<double> target = large_data;
// -> copies the entire data one by one. the two vectors own independent elements.

// Case B: Move (Fast)
std::vector<double> target = std::move(large_data);
// now, target is the new owner of this data.
// now target holds the start address of the object in the heap.
// large_data is valid. Do not assume a particular size.
```

| 비교 항목 | `int* ptr = new int[1000];`   | `std::vector<int> v(1000);`             |
| ----- | ----------------------------- | --------------------------------------- |
| Object 크기 | `sizeof(ptr)`는 플랫폼에 따라 다르다.   | `sizeof(v)`는 구현에 따라 다르다. 원소 저장 공간은 별도다. |
| Ownership   | Pointer 타입만으로는 소유자를 알 수 없다.       | vector가 원소의 수명과 저장 공간을 관리한다.                |
| 정리    | 소유자가 `delete[]`를 한 번 호출해야 한다. | Destructor가 자원을 정리한다.                          |
| 복사    | 주소가 복사돼 같은 배열을 가리킨다.          | 각 vector가 별도의 원소를 가진다.                      |

### DataManager에서 실제로 자원이 이동하는 줄

`processData`의 Parameter에 Reference를 연결하는 줄과 `my_storage`에 대입하는 줄을 찾아보자.

> [!WARNING]
> **이동 후 원본 vector의 크기가 0이라고 가정하지 말자.** 아래 출력은 한 가지 예다. 원본에 `front()`를 호출하려면 먼저 `empty()`가 거짓인지 확인한다.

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

`data`는 이름이 있으므로 식에서 lvalue다. `my_storage = std::move(data);`에서 이미 존재하는 vector의 **Move Assignment Operator**가 호출된다.

### String과 Entity의 Ownership 추적

`Entity(String&& name)`에서 `m_Name`이 생성될 때 어느 Pointer가 버퍼를 소유하는지 따라가자. 이동한 뒤 원본 Pointer를 `nullptr`로 바꾸는 이유도 설명해 보자.

<details>
<summary>전체 예제 보기 · String의 Copy Constructor와 Move Constructor</summary>

```cpp
#include <iostream>
#include <cstdint>
#include <cstring>
#include <utility> // std::move 사용을 위해 명시적으로 포함

class String {
public:
    String() : m_Data(nullptr), m_Size(0) {} // Default Constructor에서 멤버 변수 안전하게 초기화

    String(const char* string) {
        printf("Created!\n");
        m_Size = strlen(string); // \0 제외하고 진짜 글자 수만 셈.

        // 수정 1: C스타일 문자열은 끝에 널 문자('\0')가 필요하므로 m_Size + 1 크기로 할당
        m_Data = new char[m_Size + 1];
        memcpy(m_Data, string, m_Size);
        m_Data[m_Size] = '\0'; // 맨 끝에 널 문자 명시적으로 삽입
    }

    // Move Constructor
    String(String&& other) noexcept {
        printf("Moved!\n");
        m_Size = other.m_Size;
        m_Data = other.m_Data; // 원본의 주소값을 쏙 뺏어옴

        // 원본 빈 껍데기로 만들기
        other.m_Size = 0;
        other.m_Data = nullptr;
    }

    // Copy Constructor
    String(const String& other) {
        printf("Copied!\n");
        m_Size = other.m_Size;

        // 수정 1 반영: 복사할 때도 안전하게 m_Size + 1 크기로 힙 할당
        m_Data = new char[m_Size + 1];
        if (other.m_Data) memcpy(m_Data, other.m_Data, m_Size); // moved-from Object는 nullptr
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
        // 수정 2: new[] 배열로 할당한 메모리는 반드시 delete[] 로 해제해야 합니다!
        // (C++에서 delete에 nullptr을 넣는 것은 안전하므로 별도의 if문 체크는 필요 없습니다.)
        delete[] m_Data;
    }

private:
    char* m_Data = nullptr; // 선언과 동시에 nullptr 초기화 습관화
    uint32_t m_Size = 0;
};

class Entity {
public:
    // Argument 값을 그대로 복사하는 경우
    Entity(const String& name)
        : m_Name(name) {}

    // Argument 값이 Temporary Object(rvalue)여서 이사를 보내는 경우
    Entity(String&& name)
        : m_Name(std::move(name)) {} // name 자체는 lvalue이므로 다시 std::move로 묶어서 Move Constructor 호출 유도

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

</details>

> [!CAUTION]
> **Double Free는 Undefined Behavior다.** 이 예제에서 주소만 복사하고 `other.m_Data`를 그대로 두면 두 Object의 Destructor가 같은 버퍼에 `delete[]`를 호출할 수 있다. 이동한 뒤 원본 Pointer를 `nullptr`로 바꾸는 이유다.

이 예제는 생성과 소멸에 집중한다. Assignment Operator는 구현하지 않았다. 실제 코드에서는 [RAII](../05_raii_and_pointer_pitfalls/RAII.md)와 표준 컨테이너를 먼저 고려한다.

## 면접 연습

* `Tracer&& r`에서 Reference의 Declared Type과 식 `r`의 Value Category는 어떻게 다른가?
* `std::move`는 무엇을 바꾸고, Move Constructor는 무엇을 할 수 있는가?
* 이동한 표준 라이브러리 Object에 어떤 연산을 호출할 수 있는가?

<details>
<summary>답변에서 빠뜨리지 말아야 할 세 가지</summary>

1. `r`의 Declared Type은 `Tracer&&`이고 이름 `r`은 lvalue다.
2. `std::move`는 xvalue로 변환한다. 실제 자원의 이전 여부는 선택된 함수 구현에 달려 있다.
3. 별도 보장이 없으면 이동한 표준 라이브러리 Object는 유효하되 상태가 미지정이다. vector에 `empty()`를 호출할 수 있고, 비어 있지 않음을 확인한 뒤에만 `front()`를 사용한다.

</details>

> [!TIP]
> **면접에서는 이 순서로 설명하자.** 어느 Object를 가리키는가? Argument의 Value Category와 `const` 여부는 무엇인가? 어떤 Overload가 선택되는가?

[표준 초안 · Value Category](https://eel.is/c++draft/basic.lval) · [std::move](https://eel.is/c++draft/forward) · [이동 후 상태](https://eel.is/c++draft/lib.types.movedfrom)

***

## Move Semantics and Copy Elision

### Day 03 예습 · Initialization과 Assignment 구분하기

컨테이너를 직접 만들거나 저지연 코드를 읽으려면, **지금 이 줄에서 복사가 일어나는지, 이동이 일어나는지, 아무것도 안 일어나는지** 바로 말할 수 있어야 한다.

### Constructor와 Assignment Operator 추적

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
    Tracer b = a;              // Copy Constructor
    Tracer c = std::move(a);   // Move Constructor
    b = c;                     // Copy Assignment Operator
    b = std::move(c);          // Move Assignment Operator

    const Tracer d;
    Tracer e = std::move(d);   // Copy Constructor! const rvalue 는 Tracer&& 에 바인딩 못 함
}
```

| 코드 | 실행 전 상태 | 호출되는 함수 |
| --- | --- | --- |
| `Tracer b = a;` | `b`를 처음 만든다. | **Copy Constructor** |
| `b = c;` | `b`가 이미 존재한다. | **Copy Assignment Operator** |

> [!TIP]
> **`=` 앞에 새 변수를 선언했는지 확인하자.** `Tracer b = a;`는 Initialization이고, 이미 만들어진 `b`에 값을 넣는 `b = c;`는 Assignment다.

### 함수에서 값 반환하기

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
    return std::move(t);       // NRVO 를 막아서 Move Constructor 가 반드시 한 번 호출됨
}

int main() {
    std::puts("--- prvalue");  Tracer a = make_prvalue();
    std::puts("--- named");    Tracer b = make_named();
    std::puts("--- bad");      Tracer c = make_bad();
}
```

| 형태                         | 일어나는 일                             |
| -------------------------- | ---------------------------------- |
| `return T{};`              | 호출한 쪽 자리에 바로 생성 (C++17 보장)         |
| `return local;`            | NRVO 또는 move. `std::move` 를 쓰지 않는다 |
| `return std::move(local);` | 이 예제에서는 NRVO가 막히고 Move Constructor를 호출한다     |
| `return member_;`          | copy (지역 변수가 아니므로 자동 move 없음)      |

> [!WARNING]
> **`return std::move(t);`는 이 예제에서 NRVO를 막는다.** 지역 변수 `t`를 그대로 반환하면 NRVO가 가능하고, 생략되지 않아도 이 `Tracer`의 Move Constructor를 호출할 수 있다.

### 심화 · Destructor를 선언하면 Move Constructor는 어떻게 될까?

```cpp
#include <type_traits>
#include <string>

struct Zero { std::string s; };                  // Rule of 0: 전부 자동 생성

struct OnlyDtor {
    std::string s;
    ~OnlyDtor() {}                               // Destructor를 선언하면 암시적 move 가 생성되지 않음
};

static_assert(std::is_nothrow_move_constructible_v<Zero>);
static_assert(std::is_move_constructible_v<OnlyDtor>);          // 가능해 보이지만
static_assert(!std::is_nothrow_move_constructible_v<OnlyDtor>); // 실제로는 Copy Constructor 가 선택됨

int main() {}
```

> [!NOTE]
> **`is_move_constructible_v<OnlyDtor>`가 참이어도 Move Constructor가 있다는 뜻은 아니다.** 이 예제에서는 Copy Constructor의 `const OnlyDtor&`가 rvalue를 받을 수 있다.

* **Rule of 0**: 자원을 직접 소유하지 않으면 아무것도 선언하지 않는다.
* **Rule of 5**: Destructor, Copy Constructor, Copy Assignment Operator, Move Constructor, Move Assignment Operator 중 하나를 직접 써야 한다면 다섯 개를 모두 정한다.

### 심화 · vector Reallocation과 noexcept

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
    v.emplace_back();                            // Check whether reallocation occurs.
}
```

> [!TIP]
> **먼저 `capacity()`를 확인하자.** `reserve(2)`는 최소 두 칸을 확보한다. 세 번째 삽입 전후에 `capacity()`가 달라졌다면 Reallocation이 일어났다.

Reallocation 때 이동이 예외를 던질 수 있고 복사가 가능하면, 많은 구현이 원본을 보존하기 위해 복사를 선택한다. Move Constructor에 `noexcept`를 붙이고 차이를 관찰하자.

[표준 초안 · Copy Elision](https://eel.is/c++draft/class.copy.elision) · [vector 용량](https://eel.is/c++draft/vector.capacity)

### 조건 하나씩 바꿔 보기

1. 함수 반환 예제를 `-fno-elide-constructors` 로 빌드해서 출력이 어디서 달라지는지 본다. `make_prvalue` 는 왜 그대로인가?
2. `Tracer` 의 Move Constructor 를 지우면(`= delete` 가 아니라 선언 자체를 삭제) Constructor와 Assignment Operator 예제의 `std::move(a)` 는 무엇을 호출하는가?
3. 이번에는 `Tracer(Tracer&&) = delete;` 로 바꾼다. 위와 왜 다른가?

### 면접 꼬리 질문

* `std::move` 는 런타임에 무슨 일을 하는가?
* moved-from Object에 해도 되는 연산은 무엇인가?
* `const T` Object를 `std::move` 하면 왜 복사되는가?
* RVO 와 NRVO 의 차이는? 어느 쪽이 보장되는가?
* Move Constructor 에 `noexcept` 를 왜 붙이는가?
* 이름 있는 `T&&` Parameter는 lvalue 인가 rvalue 인가?

### 1주차 최종 과제

`vector<T>` 구현. 요구사항은 [Custom Vector](../05_raii_and_pointer_pitfalls/exception_safety.md#8-custom-vector)에 있다. 예외 안전성까지 읽고 시작한다.
