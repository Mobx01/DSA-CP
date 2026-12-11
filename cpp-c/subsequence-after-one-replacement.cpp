/*Leetcode ps-3983. Subsequence After One Replacement
You are given two strings s and t consisting of lowercase English letters.
You may choose at most one index in s and replace the character at that index with any lowercase English letter.
Return true if it is possible to make s a subsequence of t; otherwise, return false.*/




/* Approach - Buggy Two-Pointer Attempt / Make String a Subsequence Using Cyclic Increments (Needs Fix: Time O(N + M), Space O(1))
 * Attempts to match characters of `s` against target subsequence `t` using two index pointers `a` and `b`, but contains critical logic bugs in length validation, cyclic character increments, and pointer updates.
 * * Observation:
 * - (Length Check Inverted): `if (n > m) return false;` rejects valid inputs whenever `s` (`n`) is longer than `t` (`m`). Because `t` must be a subsequence of `s`, `s` needs at least `m` characters (`n >= m`), so `n < m` is the impossible case.
 * - (Missing Cyclic Increment & Broken Pointer Transitions): Each character `ch` in `s` can either stay `ch` or advance cyclically by one letter (`ch == 'z' ? 'a' : ch + 1`) to match `t[j]`. Currently, cyclic increments are never checked, `b = min(a + 1, b + 1)` clobbers `b`'s scan progress, and `a++` runs unconditionally after the `while` loop even if `t[a + 1]` did not match.
 * - (Clean Two-Pointer Invariant): Maintain a single index `j = 0` into `t` while iterating `ch` across `s`. Let `nxt = (ch == 'z') ? 'a' : static_cast<char>(ch + 1)`. Whenever `j < m && (t[j] == ch || t[j] == nxt)`, advance `j++`. After scanning `s`, return `j == m` in O(N + M) time and O(1) space.
 */



class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.length() , m = t.length();
        if(n > m) return false;

        int a = -1;
        int b = -1;

        for(char ch : s){
            while(b+1 < m && t[b+1] != ch)b++;
            b = min(a+1,b+1);
            while(a+1 < m && t[a+1] != ch)a++;
            a++;

            if(b >= m)return false;
        }
        return true;
    }
};
