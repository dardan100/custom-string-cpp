# Custom String Class – C++

A custom implementation of a string class in C++17, built from scratch using dynamic memory allocation, RAII, and object-oriented programming principles.

The project focuses on understanding how string classes manage memory internally, including resource ownership, object lifetime, deep copying, move semantics, and operator overloading.

## Project Objectives

- Understand dynamic memory allocation and deallocation.
- Implement resource management using RAII.
- Apply the Rule of Five.
- Understand deep copy and ownership transfer.
- Practice pointers and references.
- Implement operator overloading.
- Improve exception safety.
- Develop automated unit tests.

## Features

### Memory Management

- Dynamic character buffer allocation.
- Automatic resource cleanup through the destructor.
- Deep copy semantics.
- Move semantics and ownership transfer.
- Self-assignment protection.
- Support for moved-from objects.

### Basic String Operations

- Default constructor
- Parameterized constructor
- `length()`
- `empty()`
- `c_str()`
- `clear()`

### Rule of Five

- Destructor
- Copy constructor
- Copy assignment operator
- Move constructor
- Move assignment operator

### Operator Overloading

- `operator[]` — Character access with bounds checking
- `operator==` — Equality comparison
- `operator!=` — Inequality comparison
- `operator+` — String concatenation
- `operator+=` — Concatenation assignment
- `operator<<` — Stream insertion

### String Manipulation

- `append()`
- `substring()`

## Project Structure

```text
CustomString/
├── include/
│   └── String.h
├── src/
│   └── String.cpp
├── tests/
│   └── StringTests.cpp
├── main.cpp
├── README.md
└── .gitignore
```

## Usage Example

```cpp
#include <iostream>
#include "include/String.h"

int main()
{
    String a("Hello");
    String b("World");

    String c = a + String(" ") + b;

    std::cout << c << '\n';

    c[0] = 'Y';

    std::cout << c << '\n';

    String sub = c.substring(0, 5);

    std::cout << sub << '\n';

    return 0;
}
```

Expected output:

```text
Hello World
Yello World
Yello
```

## Copy and Move Semantics

```cpp
String a("Developer");

// Deep copy
String b = a;

// Ownership transfer
String c = std::move(a);
```

The copy constructor creates an independent character buffer, while the move constructor transfers ownership of the existing buffer without copying its characters.

The moved-from object remains valid and empty.

## Building the Project

### Requirements

- C++17-compatible compiler
- GCC, Clang, or another compatible C++ compiler

### Compile

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp src/String.cpp -o main.exe
```

### Run on Windows

```powershell
.\main.exe
```

## Unit Testing

The project includes 24 unit test functions covering:

| Category | Tests |
|---|---:|
| Basic functionality | 6 |
| Rule of Five | 6 |
| Operators and string methods | 7 |
| Edge cases and exceptions | 5 |
| Total | 24 |

The tests use the standard C++ `assert()` macro and a reusable test runner based on function pointers.

### Compile Tests

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/StringTests.cpp src/String.cpp -o StringTests.exe
```

### Run Tests

```powershell
.\StringTests.exe
```

Expected successful result:

```text
All 24 tests passed!
```

## Memory Safety Testing

The project can be tested using AddressSanitizer and UndefinedBehaviorSanitizer on supported toolchains.

```bash
g++ -std=c++17 -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer tests/StringTests.cpp src/String.cpp -o StringTestsSanitized
```

Run on Linux or WSL:

```bash
ASAN_OPTIONS=detect_leaks=1 ./StringTestsSanitized
```

These tools help detect issues such as:

- Memory leaks, where supported
- Heap buffer overflows
- Use-after-free
- Double deletion
- Invalid memory access
- Certain types of undefined behavior

## C++ Concepts Demonstrated

- Object-oriented programming
- Encapsulation
- Pointers and references
- Pointer arithmetic
- Dynamic memory allocation
- Resource Acquisition Is Initialization (RAII)
- Resource ownership
- Object lifetime
- Deep copy and shallow copy
- Copy semantics
- Move semantics
- Rule of Five
- Operator overloading
- Const correctness
- Exception handling
- Function pointers
- Unit testing

## Design Decisions

The class directly manages a dynamically allocated character buffer to demonstrate low-level resource management.

Unlike production code that typically uses `std::string` or standard resource-managing types, this project intentionally implements memory management manually for educational purposes.

The subscript operator performs bounds checking and throws `std::out_of_range` for invalid indices.

## Limitations and Future Improvements

- Capacity management and amortized allocation.
- Iterator support.
- Search and replace operations.
- Additional exception-safety tests.
- CMake build configuration.
- Continuous integration using GitHub Actions.
- Additional validation for extreme input sizes.

## Author

**Dardan Nuredini**

Developed as a C++ learning and portfolio project focused on memory management, modern C++ concepts, and software engineering fundamentals.
