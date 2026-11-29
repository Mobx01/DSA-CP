/*Leetcode ps-1352. Product of the Last K Numbers
Design an algorithm that accepts a stream of integers and retrieves the product of the last k integers of the stream.
Implement the ProductOfNumbers class:
ProductOfNumbers() Initializes the object with an empty stream.
void add(int num) Appends the integer num to the stream.
int getProduct(int k) Returns the product of the last k numbers in the current list. You can assume that always the current list has at least k numbers.
The test cases are generated so that, at any time, the product of any contiguous sequence of numbers will fit into a single 32-bit integer without overflowing.*/



/* Approach - Zero-Resetting Prefix Product Array / Product of the Last K Numbers (Time: O(1) amortized per op, Space: O(N))
 * Basically, we replace brute-force window multiplications with a rolling prefix product array that resets to `{1}` on zero, turning any non-zero suffix product into a single division in $O(1)$ time!
 * * Observation: 
 * - The absolute core of this architecture is the Zero-Reset Prefix Product Invariant (LeetCode 1352 - Product of the Last K Numbers)! Any product window of length `k` that spans across a `0` evaluates to `0`. Resetting `prefix = {1}` whenever `add(0)` occurs means `prefix.size() - 1` equals the count of non-zero elements added since the most recent zero. If `k >= n` (where `n = prefix.size()`), the last `k` elements must include that zero (or a position before it), so returning `0` is exact.
 * - (Exact Division & Overflow Guard): Because all stored elements in the non-zero segment divide cleanly along prefix boundaries, `prefix[n - 1] / prefix[n - 1 - k]` recovers the exact suffix product without division by zero. Note that `prefix` uses `int`—if intermediate products exceed `INT_MAX` on larger constraints, switching `vector<int>` to `vector<long long>` prevents signed integer overflow.
 * - (Optimal Complexity): Each `add` and `getProduct` runs in $O(1)$ time ($O(1)$ amortized per `add` even when resetting `{1}`), using $O(N)$ auxiliary space in the worst case across $N$ additions.
 * * How it runs:
 * First, we initialize `prefix` with `{1}` as the multiplicative identity after the most recent zero.
 * On `add(num)`: if `num == 0`, we reset `prefix = {1}`; otherwise, we append `prefix.back() * num`.
 * On `getProduct(k)`: if `k >= prefix.size()`, we return `0`; otherwise, we divide `prefix[n - 1]` by `prefix[n - 1 - k]` to get the product of the last `k` numbers.
 */



class ProductOfNumbers {
    vector<int> prefix{1};  // prefix[i]: the product of the first i numbers after the last zero

public:
    void add(int num) {
        if (num == 0)
            prefix = {1};  // a window that reaches this zero is 0, so forget everything before it
        else
            prefix.push_back(prefix.back() * num);
    }

    int getProduct(int k) {
        int n = prefix.size();
        if (k >= n)  // the window reaches back to a zero
            return 0;
        return prefix[n - 1] / prefix[n - 1 - k];
    }
};
