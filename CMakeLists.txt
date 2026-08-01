cmake_minimum_required(VERSION 3.15)
project(InfixPostfixExpressionEvaluator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# Strict Compiler Warnings Configuration
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Core Library
add_library(solver_lib src/ExpressionSolver.cpp)

# Main Application Executable
add_executable(expression_evaluator src/main.cpp)
target_link_libraries(expression_evaluator PRIVATE solver_lib)

# Automated Test Executable
add_executable(test_solver tests/test_solver.cpp)
target_link_libraries(test_solver PRIVATE solver_lib)

enable_testing()
add_test(NAME solver_unit_tests COMMAND test_solver)
