
        function solveExpr() {
            document.getElementById('demoBody').innerHTML = `
                <div>$ ./infix_solver "3 + 4 * ( 2 - 1 )"</div>
                <div style="color: #4ade80; margin-top: 8px;">[1] Infix Input: 3 + 4 * ( 2 - 1 )</div>
                <div style="color: #4ade80;">[2] Shunting-Yard RPN: 3 4 2 1 - * +</div>
                <div style="color: #4ade80;">[3] Stack Evaluation Step: 2 - 1 = 1</div>
                <div style="color: #4ade80;">[4] Stack Evaluation Step: 4 * 1 = 4</div>
                <div style="color: #4ade80;">[5] Stack Evaluation Step: 3 + 4 = 7</div>
                <div style="color: #e2e8f0; margin-top: 8px;">[RESULT] Final Answer = 7.0000</div>
            `;
        }
        document.getElementById('demoBody').innerHTML = `
            <div>
                <button class="term-btn" onclick="solveExpr()">Evaluate Expression: "3 + 4 * ( 2 - 1 )"</button>
            </div>
            <div>$ Click button to visualize Shunting-Yard stack evaluation...</div>
        `;
        