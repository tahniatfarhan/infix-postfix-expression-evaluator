#ifndef EXPRESSIONSOLVER_HPP
#define EXPRESSIONSOLVER_HPP

#include <string>
#include <stdexcept>

class ExpressionSolver {
private:
    int getPriority(char op) const;
    bool areBracketsBalanced(const std::string& expr) const;

public:
    ExpressionSolver() = default;

    /**
     * Converts an Infix arithmetic expression to Postfix notation (Reverse Polish Notation)
     * using Dijkstra's Shunting-Yard algorithm.
     * Throws std::invalid_argument if parentheses are unbalanced or tokens are invalid.
     */
    std::string infixToPostfix(const std::string& expr) const;

    /**
     * Evaluates a Postfix arithmetic expression string using a stack.
     * Throws std::invalid_argument on stack underflow/malformed tokens,
     * or std::domain_error on division by zero.
     */
    double evaluatePostfix(const std::string& postfix) const;

    /**
     * Helper method to solve an infix expression directly.
     */
    double solveInfix(const std::string& infixExpr) const;
};

#endif // EXPRESSIONSOLVER_HPP
