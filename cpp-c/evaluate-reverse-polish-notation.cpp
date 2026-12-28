/*leetcode ps- Evaluate Reverse Polish Notation
You are given an array of strings tokens that represents an arithmetic expression in a Reverse Polish Notation.
Evaluate the expression. Return an integer that represents the value of the expression.
Note that:

The valid operators are '+', '-', '*', and '/'.
Each operand may be an integer or another expression.
The division between two integers always truncates toward zero.
There will not be any division by zero.
The input represents a valid arithmetic expression in a reverse polish notation.
The answer and all the intermediate calculations can be represented in a 32-bit integer.
*/


/* Approach - Postfix Stack Evaluation with Explicit Operand Order / Evaluate Reverse Polish Notation (Time: O(N), Space: O(N))
 * Scans `tokens` left to right, pushing parsed integers onto `stk` and popping `rhs` then `lhs` on operators to evaluate `lhs <op> rhs` and push the result back.
 * * Observation:
 * - The core invariant is LIFO Operand Ordering (LeetCode 150 - Evaluate Reverse Polish Notation): in postfix order, the most recently pushed operand is the right-hand side (`rhs`) and the second-most-recent is the left-hand side (`lhs`). Naming them `rhs` and `lhs` avoids the classic sign/divisor swap bug on `-` and `/`.
 * - (Truncation & Overflow Hygiene): C++ integer division truncates toward zero, matching the problem's division semantics. For `res = lhs * rhs` (and `lhs + rhs` / `lhs - rhs`), intermediate signed 32-bit overflow is UB if test cases exceed `INT_MAX`/`INT_MIN`, though standard constraints stay in `int`; `long long` intermediates are a safe defensive upgrade if ever needed.
 * - (Optimal Complexity): Each token is pushed and popped at most once, giving O(N) time and O(N) stack space.
 * * How it runs:
 * Iterates through `tokens`; if `isOperator(s)` is true, pops `rhs` then `lhs`, computes `lhs <op> rhs`, and pushes `res`.
 * Otherwise parses `s` with `stoi(s)` and pushes it onto `stk`, returning `stk.top()` at the end.
 */



class Solution {
public:
    bool isOperator(const string& c) {
        return c == "+" || c == "-" || c == "*" || c == "/";
    }

    int evalRPN(vector<string>& tokens) {
        stack<int> stk;
        for (const string& s : tokens) {
            if (isOperator(s)) {
                int rhs = stk.top();
                stk.pop();
                int lhs = stk.top();
                stk.pop();

                int res = 0;
                if (s == "+") {
                    res = lhs + rhs;
                } else if (s == "-") {
                    res = lhs - rhs;
                } else if (s == "*") {
                    res = lhs * rhs;
                } else { // "/"
                    res = lhs / rhs;
                }
                stk.push(res);
            } else {
                stk.push(stoi(s));
            }
        }
        return stk.top();
    }
};
