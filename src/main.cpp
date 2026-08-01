#include "ExpressionSolver.hpp"

#include <iostream>
#include <string>

int main() {
    ExpressionSolver solver;
    std::string expression;
    int choice = 0;

    std::cout << "=========================================\n";
    std::cout << "  INFIX TO POSTFIX EXPRESSION EVALUATOR  \n";
    std::cout << "  Dijkstra's Shunting-Yard Algorithm     \n";
    std::cout << "=========================================\n";

    do {
        std::cout << "\n--- MENU ---\n";
        std::cout << "1. Evaluate Infix Expression\n";
        std::cout << "2. Exit\n";
        std::cout << "Enter choice: ";

        if (!(std::cin >> choice)) {
            std::cout << "  [!] Invalid choice. Please enter 1 or 2.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (choice == 1) {
            std::cout << "Enter Infix Expression (e.g., (2 + 3) * 4): ";
            std::getline(std::cin, expression);

            try {
                std::string postfix = solver.infixToPostfix(expression);
                std::cout << "  [+] Postfix Expression: " << postfix << "\n";

                double result = solver.evaluatePostfix(postfix);
                std::cout << "  [+] Evaluation Result : " << result << "\n";
            } catch (const std::exception& e) {
                std::cout << "  [!] Error: " << e.what() << "\n";
            }
        }
    } while (choice != 2);

    std::cout << "\nThank you for using Expression Evaluator. Goodbye!\n";
    return 0;
}
