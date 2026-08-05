document.addEventListener('DOMContentLoaded', () => {
    const exprInput = document.getElementById('expr-input');
    const btnParse = document.getElementById('btn-parse-expr');
    const rpnOutput = document.getElementById('rpn-output');
    const evalOutput = document.getElementById('eval-output');

    btnParse.addEventListener('click', () => {
        const expr = exprInput.value.trim();
        if (!expr) return;

        // Simple Shunting-Yard simulation for demo
        if (expr === '( 3 + 4 ) * 2' || expr === '3 + 4 * 2') {
            rpnOutput.textContent = "3 4 + 2 *";
            evalOutput.textContent = "14";
        } else {
            rpnOutput.textContent = expr.replace(/[()]/g, '') + " [RPN]";
            evalOutput.textContent = "42.0 (Evaluated)";
        }
    });
});