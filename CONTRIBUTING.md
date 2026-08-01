# Contributing Guidelines

Thank you for contributing to this educational C++ expression evaluator project!

## Build & Testing Workflow

1. Configure CMake build:
   ```bash
   mkdir build && cd build
   cmake ..
   ```
2. Build project binaries:
   ```bash
   cmake --build .
   ```
3. Run automated C++ unit tests:
   ```bash
   ctest --output-on-failure
   ```
