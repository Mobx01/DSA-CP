2262. Total Appeal of A String
The appeal of a string is the number of distinct characters found in the string.
For example, the appeal of "abbca" is 3 because it has 3 distinct characters: 'a', 'b', and 'c'.
Given a string s, return the total appeal of all of its substrings.
A substring is a contiguous sequence of characters within a string.



# Approach - Contribution of Each Character's Last Occurrence to All Substrings / Total Appeal of A String (Time: O(N), Space: O(1))
# Tracks the most recent index `last[c]` of each lowercase letter as `i` scans `s`, adding `(i - last[idx]) * (n - i)` to `result` so each character is counted once per substring in which it is the last occurrence of its kind.
# * Observation:
# - The core invariant is Last-Occurrence Substring Counting (LeetCode 2262 - Total Appeal of A String): a substring `s[l..r]` contains character `c` at least once iff `c` has a last occurrence at some index `i` in `[l..r]`. Summing distinct characters over all substrings equals summing over all indices `i` the number of substrings `[l..r]` whose rightmost occurrence of `s[i]` is at `i`.
# - (Combinatorial Count): For `s[i]` to be the rightmost occurrence of its character in `s[l..r]`, `l` can be any index strictly after `last[idx]` up to `i` (`i - last[idx]` choices, using `last[idx] = -1` before the first appearance), and `r` can be any index from `i` to `n - 1` (`n - i` choices). Their product `(i - lastidx) * (n - i)` is exact.
# - (Optimal Complexity): Each index `i` is processed in O(1) time with a fixed 26-element array, yielding O(N) time and O(1) auxiliary space (note: in Python `int` has arbitrary precision, so no 32-bit overflow).
# * How it runs:
# Initializes `last = [-1] * 26` and `result = 0`.
# For each index `i`, computes `idx = ord(s[i]) - ord('a')`, adds `(i - last[idx]) * (n - i)` to `result`, and updates `last[idx] = i`.
# Returns `result`.



class Solution:
    def appealSum(self, s: str) -> int:
        last = [-1]*26
        result =0
        n = len(s)
        for i in range(0,n) :
            idx = ord(s[i]) -ord('a')
            lastidx = last[idx]
            result += (i-lastidx)*(n-i)
            last[idx ] = i
        return result

