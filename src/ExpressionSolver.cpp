#include "ExpressionSolver.hpp"

#include <iostream>
#include <stack>
#include <sstream>
#include <cctype>
#include <cmath>

int ExpressionSolver::getPriority(char op) const {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

bool ExpressionSolver::areBracketsBalanced(const std::string& expr) const {
    std::stack<char> tempStack;
    for (char ch : expr) {
        if (ch == '(') {
            tempStack.push(ch);
        } else if (ch == ')') {
            if (tempStack.empty()) return false;
            tempStack.pop();
        }
    }
    return tempStack.empty();
}

std::string ExpressionSolver::infixToPostfix(const std::string& expr) const {
    if (expr.empty()) {
        throw std::invalid_argument("Empty expression provided.");
    }
    if (!areBracketsBalanced(expr)) {
        throw std::invalid_argument("Unbalanced parentheses detected in expression.");
    }

    std::stack<char> opStack;
    std::string postfix;

    for (size_t i = 0; i < expr.length(); ++i) {
        char ch = expr[i];
        if (std::isspace(ch)) continue;

        // Parse multi-digit numbers and decimals
        if (std::isdigit(ch) || ch == '.') {
            while (i < expr.length() && (std::isdigit(expr[i]) || expr[i] == '.')) {
                postfix += expr[i];
                i++;
            }
            postfix += ' ';
            i--;
        }
        else if (ch == '(') {
            opStack.push(ch);
        }
        else if (ch == ')') {
            while (!opStack.empty() && opStack.top() != '(') {
                postfix += opStack.top();
                postfix += ' ';
                opStack.pop();
            }
            if (!opStack.empty() && opStack.top() == '(') {
                opStack.pop();
            }
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            while (!opStack.empty() && getPriority(opStack.top()) >= getPriority(ch)) {
                postfix += opStack.top();
                postfix += ' ';
                opStack.pop();
            }
            opStack.push(ch);
        }
        else {
            throw std::invalid_argument(std::string("Invalid character encountered in expression: '") + ch + "'");
        }
    }

    while (!opStack.empty()) {
        if (opStack.top() == '(' || opStack.top() == ')') {
            throw std::invalid_argument("Mismatched parentheses in expression.");
        }
        postfix += opStack.top();
        postfix += ' ';
        opStack.pop();
    }

    return postfix;
}

double ExpressionSolver::evaluatePostfix(const std::string& postfix) const {
    if (postfix.empty()) {
        throw std::invalid_argument("Cannot evaluate empty postfix expression.");
    }

    std::stack<double> valStack;
    std::stringstream ss(postfix);
    std::string token;

    while (ss >> token) {
        // Check if token is a number
        bool isNumber = false;
        try {
            size_t pos = 0;
            double num = std::stod(token, &pos);
            if (pos == token.length()) {
                valStack.push(num);
                isNumber = true;
            }
        } catch (...) {
            isNumber = false;
        }

        if (!isNumber) {
            // Operator evaluation: requires at least 2 operands on stack
            if (valStack.size() < 2) {
                throw std::invalid_argument("Malformed expression: stack underflow for operator '" + token + "'. Missing operand.");
            }

            double val2 = valStack.top(); valStack.pop();
            double val1 = valStack.top(); valStack.pop();
            double result = 0.0;

            if (token == "+") {
                result = val1 + val2;
            } else if (token == "-") {
                result = val1 - val2;
            } else if (token == "*") {
                result = val1 * val2;
            } else if (token == "/") {
                if (std::abs(val2) < 1e-12) {
                    throw std::domain_error("Division by zero error.");
                }
                result = val1 / val2;
            } else {
                throw std::invalid_argument("Unrecognized operator token: '" + token + "'");
            }

            valStack.push(result);
        }
    }

    if (valStack.size() != 1) {
        throw std::invalid_argument("Malformed expression: extra operands remaining on stack.");
    }

    return valStack.top();
}

double ExpressionSolver::solveInfix(const std::string& infixExpr) const {
    std::string postfix = infixToPostfix(infixExpr);
    return evaluatePostfix(postfix);
}
