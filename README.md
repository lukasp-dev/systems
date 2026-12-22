# System Study Repository

This repository is a personal C++ study workspace used to build practical skills
through small programs, algorithm exercises, and focused experiments.

## Goals

1. Build a strong understanding of core C++ syntax and semantics.
2. Practice problem-solving with algorithms and data structures.
3. Improve debugging, testing, and code-reading habits.
4. Keep reusable examples for interview prep and daily reference.

## Repository layout

- `Cpp/`: C++ language study.
  - `basics/`: core grammar and OOP, value categories, type deduction, RAII,
    pointers, templates, concurrency, and lambdas.
  - `CppNuts/`: C++ interview questions.
- `algorithms/`: algorithm exercises and problem-focused implementations.
- `data_structures/`: data structure implementations.
- `class_design/`: small class design exercises.
- `oop/`: object-oriented programming example.
- `coding_and_debugging/`: floating point, macros, operators, and common mistakes.
- `OS/`: operating system notes and code (OSTEP, MiniOS).
- `system-and-networks/`: networking and thread notes.
- `linux/`: Linux filesystem notes.
- `memory/`, `no_code_programming/`: notes on how memory works.
- `pictures/`: images used in the notes.
- `sandbox/`: compile and run anything you want.

## Prerequisites

- A C++ compiler with C++17 support (for example: `g++`, `clang++`, MSVC).
- A terminal (PowerShell, Command Prompt, Bash, or similar).
- Optional: an editor/IDE such as VS Code, CLion, or Visual Studio.

## Build and run

### macOS (Apple clang)

Use `xcrun` so that Apple clang is picked. On my machine a plain `clang++`
resolves to a Homebrew LLVM build whose AddressSanitizer binaries do not run.

```bash
# AddressSanitizer + UndefinedBehaviorSanitizer
xcrun --sdk macosx clang++ -std=c++20 -Wall -Wextra -g \
  -fsanitize=address,undefined main.cpp -o main && ./main

# ThreadSanitizer (cannot be combined with AddressSanitizer)
xcrun --sdk macosx clang++ -std=c++20 -Wall -Wextra -g \
  -fsanitize=thread main.cpp -o main && ./main
```

### Linux (g++)

```bash
g++ -Wall -Wextra -Werror -std=c++17 1_hello_world.cpp -o hello
./hello
```

### Windows (MinGW g++)

```powershell
g++ -Wall -Wextra -Werror -std=c++17 .\1_hello_world.cpp -o hello.exe
.\hello.exe
```

### Sandbox quick run (Windows, `sandbox`)

```powershell
cd .\sandbox
.\build-and-run
```

### Windows (MSVC)

```powershell
cl /W4 /EHsc /std:c++17 1_hello_world.cpp
.\1_hello_world.exe
```

## Study approach

- Keep each example focused on one concept.
- Prefer readable, self-contained code over clever shortcuts.
- Add comments only when they explain intent or non-obvious tradeoffs.
- Revisit old exercises and refactor them with better style over time.

## Notes

- This is a personal learning repository.
- Please do not reuse this content for commercial use or academic submission
  without permission.
