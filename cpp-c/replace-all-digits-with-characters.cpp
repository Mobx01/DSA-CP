/*Leetcode ps-1844. Replace All Digits with Characters
You are given a 0-indexed string s that has lowercase English letters in its even indices and digits in its odd indices.
You must perform an operation shift(c, x), where c is a character and x is a digit, that returns the xth character after c.
For example, shift('a', 5) = 'f' and shift('x', 0) = 'x'.
For every odd index i, you want to replace the digit s[i] with the result of the shift(s[i-1], s[i]) operation.
Return s after replacing all digits. It is guaranteed that shift(s[i-1], s[i]) will never exceed 'z'.
Note that shift(c, x) is not a preloaded function, but an operation to be implemented as part of the solution.

*/



/* Approach - Even-Index Character Anchor with Modular Alphabet Shift / Replace All Digits with Characters (Time: O(N), Space: O(N))
 * Scans even indices `i` (`0, 2, 4, ...`), appends `s[i]` directly, and shifts `s[i]` forward by digit `s[i + 1] - '0'` modulo `26` whenever `i + 1 < n`.
 * * Observation:
 * - The core invariant is Even-Position Letter Anchor (LeetCode 1844 - Replace All Digits with Characters): in a valid input string of length `n`, every even index `2k` holds a lowercase letter and every odd index `2k + 1` holds a digit specifying how far to shift the preceding letter `s[2k]`. Computing `(c - 'a' + k) % 26` maps directly onto the 26-letter lowercase alphabet in `O(1)` time without needing a lookup table `alp`.
 * - (Direct Arithmetic vs. Table & Preallocation): `static_cast<char>('a' + ((c - 'a' + k) % 26))` eliminates the `26`-element `vector<char> alp` member and avoids extra indexing, while `ans.reserve(n)` avoids repeated string reallocations as characters are appended.
 * - (Optimal Complexity): Iterating `i += 2` across `n` characters visits each character once, running in O(N) time and O(N) output space (O(1) extra space beyond the result string).
 * * How it runs:
 * Loops `i` from `0` to `n - 1` in steps of `2`, appending `s[i]` to `ans`.
 * If `i + 1 < n`, converts `s[i + 1] - '0'` to an integer shift `k`, computes the shifted lowercase character, and appends it to `ans`.
 * Returns `ans`.
 */



class Solution {
public:
    vector<char> alp = {'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'};
    char shift(char c , int k){
        int i = c -'a';
        int j = (i + k)%26;
        return alp[j];
    }
    string replaceDigits(string s) {
        string ans = "";
        int n = s.length();
        for(int i=0;i<n;i+=2){
            ans += s[i];
            if (i + 1 < n) {
                ans += shift(s[i], s[i + 1] - '0');
            }
        }
        return ans;
    }
};
