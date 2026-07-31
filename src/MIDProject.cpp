#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <cctype>
using namespace std;

class ExpressionSolver {
private:
    // Helper function to check operator priority
    int getPriority(char op) {
        if (op == '*' || op == '/') return 2;
        if (op == '+' || op == '-') return 1;
        return 0;
    }

    // Advanced: Check if brackets are balanced
    bool areBracketsBalanced(string expr) {
        stack<char> tempStack;
        for (int i = 0; i < expr.length(); i++) {
            char ch = expr[i];
            if (ch == '(') tempStack.push(ch);
            else if (ch == ')') {
                if (tempStack.empty()) return false;
                tempStack.pop();
            }
        }
        return tempStack.empty();
    }

public:
    // Convert Infix to Postfix
    string infixToPostfix(string expr) {
        if (!areBracketsBalanced(expr)) return "Error";

        stack<char> opStack;
        string postfix = "";

        for (int i = 0; i < expr.length(); i++) {
            char ch = expr[i];
            if (ch == ' ') continue;

            // Handle numbers (multi-digit and decimals)
            if (isdigit(ch) || ch == '.') {
                while (i < expr.length() && (isdigit(expr[i]) || expr[i] == '.')) {
                    postfix += expr[i];
                    i++;
                }
                postfix += ' ';
                i--;
            }
            else if (ch == '(') opStack.push(ch);
            else if (ch == ')') {
                while (!opStack.empty() && opStack.top() != '(') {
                    postfix += opStack.top();
                    postfix += ' ';
                    opStack.pop();
                }
                opStack.pop();
            }
            else {
                while (!opStack.empty() && getPriority(opStack.top()) >= getPriority(ch)) {
                    postfix += opStack.top();
                    postfix += ' ';
                    opStack.pop();
                }
                opStack.push(ch);
            }
        }
        while (!opStack.empty()) {
            postfix += opStack.top();
            postfix += ' ';
            opStack.pop();
        }
        return postfix;
    }

    // Evaluate with simple step-by-step output
    double evaluatePostfix(string postfix) {
        stack<double> valStack;
        stringstream ss(postfix);
        string token;

        cout << "\n    Calculation Steps    " << endl;

        while (ss >> token) {
            // If token is a number
            if (isdigit(token[0]) || (token.length() > 1 && token[0] == '-')) {
                valStack.push(stod(token));
            }
            // If token is an operator
            else {
                double val2 = valStack.top(); valStack.pop();
                double val1 = valStack.top(); valStack.pop();
                double result = 0;

                // Perform calculation
                if (token == "+") result = val1 + val2;
                else if (token == "-") result = val1 - val2;
                else if (token == "*") result = val1 * val2;
                else if (token == "/") result = val1 / val2;

                // Print the step clearly
                cout << val1 << " " << token << " " << val2 << " = " << result << endl;

                valStack.push(result);
            }
        }

        return valStack.top();
    }
};

int main() {
    ExpressionSolver solver;
    string expression;
    int choice;

    do {
        cout << "\n    EXPRESSION EVALUATOR    " << endl;
        cout << "1. Evaluate an Expression" << endl;
        cout << "2. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            cout << "Enter Infix Expression: ";
            getline(cin, expression);

            string postfix = solver.infixToPostfix(expression);

            if (postfix == "Error") {
                cout << "Error: Unbalanced Brackets!" << endl;
            } else {
                cout << "Postfix Expression: " << postfix << endl;
                double ans = solver.evaluatePostfix(postfix);
                cout << "Final Result: " << ans << endl;
            }
        }

    } while (choice != 2);

    return 0;
}
