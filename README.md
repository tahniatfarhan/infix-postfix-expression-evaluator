# Infix to Postfix Expression Evaluator (C++ DSA)

[![C++ CMake CI Suite](https://github.com/tahniatfarhan/infix-postfix-expression-evaluator/actions/workflows/ci.yml/badge.svg)](https://github.com/tahniatfarhan/infix-postfix-expression-evaluator/actions/workflows/ci.yml)
[![CodeQL Analysis](https://github.com/tahniatfarhan/infix-postfix-expression-evaluator/actions/workflows/codeql.yml/badge.svg)](https://github.com/tahniatfarhan/infix-postfix-expression-evaluator/actions/workflows/codeql.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C++17 Standard](https://img.shields.io/badge/C%2B%2B-17%2B-blue.svg)](https://en.cppreference.com/)
[![Build System: CMake](https://img.shields.io/badge/Build-CMake-red.svg)](https://cmake.org/)

> 🎓 **Academic Project Disclaimer:** This repository is an **educational laboratory project** developed for the Data Structures & Algorithms course in the BS Cyber Security degree program at UET Lahore. It demonstrates Dijkstra's **Shunting-Yard Algorithm** for converting infix expressions to postfix notation (Reverse Polish Notation) and stack-based postfix expression evaluation.

---

## 📐 Algorithm & System Architecture

### 1. Infix to Postfix Conversion (Dijkstra's Shunting-Yard Algorithm)
The Shunting-Yard algorithm uses an operator stack to reorder tokens according to operator precedence (`*`, `/` > `+`, `-`) and parentheses parenthesis grouping:

```mermaid
graph TD
    A[Infix Input Token Stream] -->|Digit / Decimal| B[Append to Postfix Output String]
    A -->|Left Parenthesis '('| C[Push to Operator Stack]
    A -->|Right Parenthesis ')'| D[Pop Stack to Output until '(']
    A -->|Operator +, -, *, /| E{Compare Top Stack Precedence}
    E -->|Higher/Equal Precedence on Stack| F[Pop Stack Operator to Output]
    E -->|Lower Precedence on Stack| G[Push Operator to Stack]
    F --> G
```

### 2. Stack Postfix Evaluation Process
1. Operands (numbers) are pushed onto a numerical evaluation stack `valStack`.
2. When an operator (`+`, `-`, `*`, `/`) is encountered, 2 operands are popped from the stack.
3. The result is calculated and pushed back onto the stack.
4. **Stack Guard:** If `valStack.size() < 2` prior to an operation, the engine throws an informative `std::invalid_argument` exception.

---

## 📊 Sample Execution Matrix

| Infix Expression Input | Converted Postfix Notation | Evaluated Result | Notes |
|---|---|---|---|
| `2 + 3 * 4` | `2 3 4 * +` | `14` | Precedence `*` over `+` |
| `(2 + 3) * 4` | `2 3 + 4 *` | `20` | Parentheses override precedence |
| `3.5 + 2.5 * 2` | `3.5 2.5 2 * +` | `8.5` | Decimals supported |
| `10 / 0` | `10 0 /` | ❌ `std::domain_error` | Division by zero trapped |
| `(2 + 3 * 4` | ❌ Unbalanced Parentheses | ❌ `std::invalid_argument` | Parentheses mismatch trapped |

---

## 📁 Repository Layout

```
infix-postfix-expression-evaluator/
├── .github/
│   ├── dependabot.yml              # Automated monthly dependency scanner
│   └── workflows/
│       ├── ci.yml                  # CMake GCC/Clang CI test workflow
│       └── codeql.yml              # CodeQL static security analyzer
├── docs/                           # Algorithm reports and flowcharts
├── include/
│   └── ExpressionSolver.hpp        # Shunting-Yard Algorithm Class Header
├── src/
│   ├── ExpressionSolver.cpp        # Algorithm implementation & stack guards
│   ├── main.cpp                    # Interactive CLI Terminal Application
│   └── MIDProject.cpp              # Legacy single-file entry point wrapper
├── tests/
│   └── test_solver.cpp             # Automated C++ unit test suite
├── CMakeLists.txt                  # CMake build configuration (-Wall -Wextra)
├── CODE_OF_CONDUCT.md              # Contributor Code of Conduct
├── CONTRIBUTING.md                 # Contribution guidelines
├── LICENSE                         # MIT License
├── README.md                       # Comprehensive Documentation
└── SECURITY.md                     # Security & Exception Safety Policy
```

---

## 🛡️ Exception Safety & Security Protections

- **Stack Underflow Protection:** Operands are verified (`valStack.size() >= 2`) prior to stack popping, throwing informative `std::invalid_argument` exceptions instead of triggering segmentation faults.
- **Division-by-Zero Protection:** Denominators are verified (`val2 != 0.0`), throwing `std::domain_error`.
- **Strict Compiler Warnings:** Built with `-Wall -Wextra -Wpedantic`.

---

## 🛠️ Build & Testing Instructions

### 1. Build with CMake
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### 2. Run Interactive CLI Application
```bash
./expression_evaluator
```

### 3. Run Automated C++ Unit Tests
```bash
ctest --output-on-failure
```

---

## 📄 License & Author

Distributed under the **MIT License**. See [`LICENSE`](LICENSE) for details.

**Author:** [Tahniat Farhan](https://github.com/tahniatfarhan) — BS Cyber Security, UET Lahore.
