#include "ExpressionSolver.hpp"

#include <cassert>
#include <iostream>
#include <cmath>
#include <stdexcept>

void testValidExpressions() {
    std::cout << "[Test 1] Testing Valid Arithmetic Expressions...\n";
    ExpressionSolver solver;

    // Basic Arithmetic & Precedence: 2 + 3 * 4 = 14
    assert(std::abs(solver.solveInfix("2 + 3 * 4") - 14.0) < 1e-6);

    // Parentheses Overriding Precedence: (2 + 3) * 4 = 20
    assert(std::abs(solver.solveInfix("(2 + 3) * 4") - 20.0) < 1e-6);

    // Decimals: 3.5 + 2.5 * 2 = 8.5
    assert(std::abs(solver.solveInfix("3.5 + 2.5 * 2") - 8.5) < 1e-6);

    // Complex Expression: 10 + 2 * (6 - 3) / 2 = 13
    assert(std::abs(solver.solveInfix("10 + 2 * (6 - 3) / 2") - 13.0) < 1e-6);

    std::cout << "  ✓ All valid expression tests passed!\n";
}

void testInvalidExpressions() {
    std::cout << "[Test 2] Testing Invalid Expression Exceptions...\n";
    ExpressionSolver solver;

    // Empty expression
    try {
        solver.solveInfix("");
        assert(false && "Should have thrown std::invalid_argument");
    } catch (const std::invalid_argument& e) {
        std::cout << "  ✓ Caught empty expression exception: " << e.what() << "\n";
    }

    // Unbalanced Parentheses
    try {
        solver.solveInfix("(2 + 3 * 4");
        assert(false && "Should have thrown std::invalid_argument");
    } catch (const std::invalid_argument& e) {
        std::cout << "  ✓ Caught unbalanced parentheses exception: " << e.what() << "\n";
    }

    // Division by zero
    try {
        solver.solveInfix("10 / 0");
        assert(false && "Should have thrown std::domain_error");
    } catch (const std::domain_error& e) {
        std::cout << "  ✓ Caught division by zero exception: " << e.what() << "\n";
    }

    // Missing Operand (Stack Underflow Guard)
    try {
        solver.evaluatePostfix("5 + ");
        assert(false && "Should have thrown std::invalid_argument");
    } catch (const std::invalid_argument& e) {
        std::cout << "  ✓ Caught stack underflow exception: " << e.what() << "\n";
    }

    // Invalid Characters
    try {
        solver.solveInfix("2 @ 3");
        assert(false && "Should have thrown std::invalid_argument");
    } catch (const std::invalid_argument& e) {
        std::cout << "  ✓ Caught invalid character exception: " << e.what() << "\n";
    }
}

int main() {
    std::cout << "=== SHUNTING-YARD EXPRESSION EVALUATOR UNIT TESTS ===\n";
    testValidExpressions();
    testInvalidExpressions();
    std::cout << "=== ALL EXPRESSION EVALUATOR TESTS PASSED SUCCESSFULLY! ===\n";
    return 0;
}
