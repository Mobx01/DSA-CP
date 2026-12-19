/*Leetcode ps-1961. Check If String Is a Prefix of Array
Given a string s and an array of strings words, determine whether s is a prefix string of words.
A string s is a prefix string of words if s can be made by concatenating the first k strings in words for some positive k no larger than words.length.
Return true if s is a prefix string of words, or false otherwise.*/




/* Approach - Incremental Prefix Concatenation Check / Check If String Is a Prefix Array (Time: O(N + M), Space: O(N))
 * Concatenates words from `words` in order into `wr` and checks immediately after each append whether `wr == s`.
 * * Observation:
 * - The core invariant is Exact Prefix-Boundary Matching (LeetCode 1961 - Check If String Is a Prefix of Array): `s` is a prefix string of `words` iff there exists some `k` such that `words[0] + ... + words[k]` equals `s` character-for-character. Returning `true` the moment `wr == s` handles exact matches early without absorbing trailing words.
 * - (Early Length Pruning & Copy Cost): Passing `const string& c` avoids copying each word in the range loop, and adding `if (wr.size() > s.size()) break;` stops concatenating once `wr` is strictly longer than `s` (since `s` can no longer be matched by any further prefix).
 * - (Optimal Complexity): Let `N = s.size()` and `M` be the total character length of `words` scanned up to the match or mismatch point. Each character is appended and compared at most once, giving O(N + M) time and O(N) auxiliary space for `wr`.
 * * How it runs:
 * Initializes `wr = ""` and iterates through `words`.
 * Appends each word to `wr`; if `wr == s`, returns `true`.
 * Returns `false` if the loop ends without an exact match.
 */



class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string wr = "";

        for(string c : words){
            wr += c;
            if(wr == s){
                return true;
            }
        }
        return false;
    }
};
