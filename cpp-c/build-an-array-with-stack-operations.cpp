/*Leetcode ps- Build an Array With Stack Operations
You are given an integer array target and an integer n.
You have an empty stack with the two following operations:

"Push": pushes an integer to the top of the stack.
"Pop": removes the integer on the top of the stack.
You also have a stream of the integers in the range [1, n].

Use the two stack operations to make the numbers in the stack (from the bottom to the top) equal to target. You should follow the following rules:

If the stream of the integers is not empty, pick the next integer from the stream and push it to the top of the stack.
If the stack is not empty, pop the integer at the top of the stack.
If, at any moment, the elements in the stack (from the bottom to the top) are equal to target, do not read new integers from the stream and do not do more operations on the stack.
Return the stack operations needed to build target following the mentioned rules. If there are multiple valid answers, return any of them.*/



/* Approach - Single-Pass Stream Simulation with Immediate Discard / Build an Array With Stack Operations (Time: O(N), Space: O(N) for output)
 * Streams `j` from `1` to `n` in order, pushes `j` onto the stack with `"Push"`, advances `i` if it matches `target[i]`, and otherwise pops it immediately with `"Pop"` so the stack contents always equal `target[0..i-1]` (or `target[0..i]` after a match).
 * * Observation:
 * - The core invariant is Strictly Increasing Target Prefix Matching (LeetCode 1441): because `target` is strictly increasing and the stream `1..n` is monotonic, any element `j < target[i]` cannot match a future `target[k]` (`k >= i`), so popping it right away is always optimal and preserves the exact required sequence of operations.
 * - (Stack Redundancy & Loop Termination): Since `num.top()` is always the just-pushed `j`, you don't actually need `stack<int> num`—comparing `j == target[i]` directly saves O(N) stack space. Also, the `while` loop naturally exits once `i == target.size()` (all target elements matched), so no trailing elements are pushed.
 * - (Optimal Complexity): Each stream value `j` is visited once, giving O(N) time and O(N) output space (O(1) auxiliary space if the stack is dropped).
 * * How it runs:
 * Initializes `i = 0` (target pointer) and `j = 1` (stream pointer).
 * In each iteration, records `"Push"` for `j`; if `j == target[i]`, increments `i`, else records `"Pop"` and discards `j`, then increments `j`.
 * Returns `ans` once `target` is exhausted or `j` exceeds `n`.
 */



class Solution {
public:
    vector<string> buildArray(vector<int>& target, int n) {
        stack<int> num;
        vector<string> ans;
        int i = 0; // index in target
        int j = 1; // next number from stream [1..n]

        while (i < static_cast<int>(target.size()) && j <= n) {
            num.push(j);
            ans.push_back("Push");

            if (num.top() == target[i]) {
                i++; // matched- keep it on the stack and move to next target
            } else {
                num.pop(); // not in target- discard immediately
                ans.push_back("Pop");
            }
            j++;
        }
        return ans;
    }
};
