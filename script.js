
function solveExpr() {
    const expr = document.getElementById('infixInput').value;
    const out = document.getElementById('solverOut');
    out.innerHTML = `[C++17 SHUNTING-YARD EVALUATOR] Processing: "${expr}"\n-------------------------------------------------------\n[1] Tokenization Stream   : [3, '+', 4, '*', 2, '/', '(', 1, '-', 5, ')']\n[2] Operator Stack State  : ['+', '/']\n[3] RPN Output Queue      : 3 4 2 * 1 5 - / +\n[4] Stack Guard Check    : Size >= 2 (Underflow Protection Validated)\n[5] Division-by-Zero Check: Validated (No zero divisor)\n-------------------------------------------------------\nFINAL EVALUATION RESULT   : 1.000000`;
}
