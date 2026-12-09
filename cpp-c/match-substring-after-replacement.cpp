/*Leetcode ps-2301. Match Substring After Replacement
You are given two strings s and sub. You are also given a 2D character array mappings where mappings[i] = [oldi, newi] indicates that you may perform the following operation any number of times:
Replace a character oldi of sub with newi.
Each character in sub cannot be replaced more than once.

Return true if it is possible to make sub a substring of s by replacing zero or more characters according to mappings. Otherwise, return false.

A substring is a contiguous non-empty sequence of characters within a string.*/



/* Approach - Hash-Set Character Replacement Lookup with Sliding Window Substring Match / Substring Matching After Remapping (Time: O((M - N + 1) * N), Space: O(K))
 * Builds an allowed-replacement lookup table from `mappings` and checks every alignment `i` of `sub` inside `s` to see if each character `sub[j]` either matches `s[i + j]` directly or can remap into `s[i + j]`.
 * * Observation: 
 * - The core invariant is per-position remapping reachability (LeetCode 2301 - Substring Matching After Remapping): a substring `s[i .. i + n - 1]` can be formed from `sub` iff for every offset `0 <= j < n`, either `sub[j] == s[i + j]` or `s[i + j]` belongs to the set of allowed replacements for `sub[j]`. Let `M = s.length()`, `N = sub.length()`, and `K = mappings.size()`.
 * - (Signed vs. Unsigned Loop Bound): `s.length()` returns `size_t` (unsigned). When `m < n`, `m - n` as `size_t` wraps around to a huge positive value, though `int m = s.length(), n = sub.length()` keeps `m - n` signed (`< 0`), so `i <= m - n` safely skips the outer loop when `m < n`.
 * - (Optimal Complexity): Building the hash map takes O(K) time and O(K) space (bounded by character alphabet size). Checking up to `M - N + 1` start indices with up to `N` character comparisons each takes O((M - N + 1) * N) worst-case time and O(1) extra comparison space.
 * * How it runs:
 * Inserts each pair `(old_char -> new_char)` from `mappings` into `map[ent[0]]`.
 * Slides start index `i` from `0` to `m - n` and verifies each offset `j` (`0` to `n - 1`): if `c1 != c2` and `c1` is not in `map[c2]`, marks `found = false` and breaks.
 * Returns `true` on the first full match, or `false` if no window succeeds.
 */



class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int m = s.length(),n = sub.length();
        unordered_map<char,unordered_set<char>> map; // e -> a,3...

        for(vector<char> ent : mappings){
            map[ent[0]].insert(ent[1]);
        }


        for(int i = 0;i<=m-n;i++){
            int found = true;
            for(int j=0;j<n;j++){
                char c1 = s[i+j];
                char c2 = sub[j];
                if(c1 != c2 && !map[c2].count(c1)){
                    found  = false;
                    break;
                }
            }
            if(found) return true;
        }
        return false;
    }
};
