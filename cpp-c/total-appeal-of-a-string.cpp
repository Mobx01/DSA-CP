/*Leetcode ps-2262. Total Appeal of A String
The appeal of a string is the number of distinct characters found in the string.

For example, the appeal of "abbca" is 3 because it has 3 distinct characters: 'a', 'b', and 'c'.
Given a string s, return the total appeal of all of its substrings.

A substring is a contiguous sequence of characters within a string.*/




/* Approach - Last-Occurrence Substring Contribution / Total Appeal of A String (Time: O(N), Space: O(1))
 * Ports the O(N) contribution formula to C++: tracks `last[26]` initialized to `-1` and adds `1LL * (i - lastidx) * (n - i)` for each index `i`, counting how many substrings `[l..r]` have `s[i]` as the rightmost occurrence of its character.
 * * Observation:
 * - The core invariant is Last-Occurrence Partitioning (LeetCode 2262 - Total Appeal of A String): every substring containing `s[i]` as the final occurrence of `idx` must start in `(last[idx], i]` (`i - lastidx` choices) and end in `[i, n - 1]` (`n - i` choices). Summing over all `i` yields the total distinct-character count across all substrings without double counting.
 * - (64-Bit Safety): `1LL * (i - lastidx) * (n - i)` promotes multiplication to `long long` before adding to `res`, avoiding 32-bit overflow when `n` is up to `10^5` (`res` can reach `~10^15`).
 * - (Optimal Complexity): Fixed `26`-element array gives O(1) extra space and O(N) time.
 * * How it runs:
 * Initializes `last` to `-1` and `res` to `0`.
 * For each `i` from `0` to `n - 1`, computes `idx = s[i] - 'a'`, adds `1LL * (i - last[idx]) * (n - i)` to `res`, and updates `last[idx] = i`.
 * Returns `res`.
 */
 
 
 
 class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26,-1);
        long long res = 0;
        int n = s.length();
        for(int i=0;i<n;i++){
            int idx = s[i]-'a';
            int lastidx = last[idx];
            res += 1LL*(i-lastidx)*(n-i);
            last[idx] = i;
        }
        return res;
    }
};


