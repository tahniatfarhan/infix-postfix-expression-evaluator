# Security Policy & Robust Exception Handling

## Input Bounds & Stack Protection

This educational C++ implementation enforces strict input validation and stack bounds checking:

1. **Stack Underflow Prevention:** Every stack retrieval operation verifies operand availability (`valStack.size() >= 2`) prior to popping, throwing an explicit `std::invalid_argument` exception on malformed token streams.
2. **Division-by-Zero Protection:** Division operations check for zero denominators (`std::abs(val2) < 1e-12`), raising an explicit `std::domain_error`.
3. **Parentheses Matching:** Parentheses matching validates string balance prior to Shunting-Yard conversion.

## Reporting Vulnerabilities

If you discover an unexpected exception leak, parsing bug, or memory vulnerability, please email **tahniatfarhan@gmail.com**.
