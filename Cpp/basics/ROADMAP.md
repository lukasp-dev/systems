# C++ proficiency 로드맵 (겨울방학 8주)

목표: 퀀트 개발자(C++) 지원. 이 문서는 C++ 자체만 다룬다. OS, 네트워크, 알고리즘은 다른 폴더에서 한다.

## 배치

원칙: 이미 다루는 주제는 기존 노트 뒤에 이어 쓰고, 담을 곳이 없는 주제만 새 파일을 만든다.

| 주 | 주제 | 내용을 추가할 노트 | 직접 구현할 파일 |
|---|---|---|---|
| 1 | 객체 수명, move, copy elision, 예외 안전성 | `02_value_categories/lvalue_and_rvalue.md`, `05_raii_and_pointer_pitfalls/RAII.md` | `05_raii_and_pointer_pitfalls/practice/vector.cpp` |
| 2 | 템플릿 특수화, forwarding, 스마트 포인터 구현 | `07_templates/template.md`, `06_pointers_deep_dive/07_unique_ptr.md`, `08_shared_and_weak_ptr.md` | `06_pointers_deep_dive/practice/shared_ptr.cpp` |
| 3 | type traits, SFINAE, concepts, `constexpr` | `07_templates/template.md`, `01_core_grammar_and_oop/14.const&volatile.md` | `07_templates/practice/optional.cpp`, `function.cpp` |
| 4 | STL 내부 구조, iterator, allocator, 알고리즘 | `08_curriculum_and_interview/02_stl_and_complexity.md` | `08_curriculum_and_interview/practice/hash_map.cpp` |
| 5 | 메모리 레이아웃, alignment, 커스텀 할당 | `06_pointers_deep_dive/04_stack_vs_heap.md`, `01_core_grammar_and_oop/10.new.md` | `06_pointers_deep_dive/practice/arena.cpp`, `pool.cpp` |
| 6 | thread, mutex, `condition_variable`, `thread_local` | `01_core_grammar_and_oop/15.multi-threading.md` | `09.concurrency/practice/thread_pool.cpp` |
| 7 | atomic, CAS, memory order, false sharing | `01_core_grammar_and_oop/15.multi-threading.md` | `09.concurrency/practice/spsc_queue.cpp` |
| 8 | 컴파일·링크, ODR, UB, 성능 측정과 최적화 | **새 파일** `11_build_ub_performance/` | `11_build_ub_performance/practice/bench.cpp` |

노트 내용은 주차를 시작할 때 추가한다. `practice/`의 파일은 직접 만든다.

## 삽입 위치

경로는 `Cpp/basics/` 기준이다. 줄 번호는 이 문서를 만든 시점의 값이고, 내용이 추가되면 밀리므로 **"위치" 열의 제목을 기준**으로 찾는다.

| 주 | 파일 | 줄 (이 줄 다음) | 위치 | 추가할 내용 |
|---|---|---|---|---|
| 1 | `02_value_categories/lvalue_and_rvalue.md` | 234 | 파일 끝 | move, copy elision |
| 1 | `05_raii_and_pointer_pitfalls/RAII.md` | 77 | 파일 끝 | 예외 안전성 |
| 2 | `07_templates/template.md` | 298 | 파일 끝 | 특수화, forwarding |
| 2 | `06_pointers_deep_dive/07_unique_ptr.md` | 53 | 파일 끝 | `unique_ptr` 구현 |
| 2 | `06_pointers_deep_dive/08_shared_and_weak_ptr.md` | 46 | 파일 끝 | `shared_ptr` 구현 |
| 3 | `07_templates/template.md` | - | 2주차에 추가한 내용 뒤 | type traits, SFINAE, concepts |
| 3 | `01_core_grammar_and_oop/14.const&volatile.md` | 108 | 파일 끝 | `constexpr` 심화 |
| 4 | `08_curriculum_and_interview/02_stl_and_complexity.md` | 169 | `## 6) Interview answer template` 앞 | 내부 구조, allocator |
| 5 | `06_pointers_deep_dive/04_stack_vs_heap.md` | 38 | 파일 끝 | 메모리 레이아웃, alignment |
| 5 | `01_core_grammar_and_oop/10.new.md` | 59 | `### Full source (10.new.cpp)` 앞 | 커스텀 할당 |
| 6 | `01_core_grammar_and_oop/15.multi-threading.md` | 247 | `### 7) Modern lifecycle note` 절 끝 | thread pool, `thread_local` |
| 7 | `01_core_grammar_and_oop/15.multi-threading.md` | 306 | 파일 끝 (`### 10)` 절 뒤) | CAS, memory order, false sharing |
| 8 | `11_build_ub_performance/build_model_and_ub.md` | - | 새 파일 | 컴파일·링크, ODR, UB |
| 8 | `11_build_ub_performance/measuring_and_optimizing.md` | - | 새 파일 | 성능 측정, 최적화 |

## 노트 구성

새로 추가하는 부분마다 아래 순서를 따른다.

1. 왜 필요한지
2. 작은 코드 조각을 단계별로 (따라 치는 부분)
3. 일부러 깨뜨려 보는 실험
4. 면접 꼬리 질문
5. 안 보고 짜는 최종 과제

## 과제를 끝내는 기준

1. 안 보고 다시 짤 수 있다.
2. `-Wall -Wextra`와 sanitizer를 통과한다.
3. 표준 라이브러리와 무엇이 다른지 설명할 수 있다.

AI는 리뷰어로만 쓴다. 먼저 직접 짜고, 그다음에 버그와 꼬리 질문을 받는다.

## 시작 전 할 일

- [ ] sanitizer가 도는 컴파일 환경 만들기 (현재 Homebrew clang은 SDK 설정이 깨져 있고, Apple clang은 AddressSanitizer가 시작되지 않음)

## 8주에 넣지 않은 것

SIMD, coroutines, ranges, `std::pmr` 심화. 지원 공고에서 요구하면 추가한다.
