/*Leetcode ps - 2053. Kth Distinct String in an Array
A distinct string is a string that is present only once in an array.
Given an array of strings arr, and an integer k, return the kth distinct string present in arr. If there are fewer than k distinct strings, return an empty string "".
Note that the strings are considered in the order in which they appear in the array.**/



/* Approach - Two-Pass Frequency Filter with Order Preservation / Kth Distinct String in an Array (Time: O(L), Space: O(L))
 * Counts occurrences of every string in `arr` using a hash map, then scans `arr` a second time to return the `k`-th string whose frequency is exactly `1` (or `""` if fewer than `k` distinct strings exist).
 * * Observation:
 * - The core invariant is First-Appearance Frequency Filtering (LeetCode 2053 - Kth Distinct String in an Array): a string is "distinct" in the problem's sense iff its total count across `arr` is `1`. Because the second pass iterates in original array order, the `k`-th string with `freq[s] == 1` is guaranteed to be the answer.
 * - (Copy & Hash Hygiene): Both loops iterate `for (string s : arr)`, copying every string value; switching to `const string& s` avoids unnecessary heap allocations during reads. Also note `unordered_map` can degrade on adversarial hash collisions in competitive settings, though LeetCode constraints generally accept it.
 * - (Optimal Complexity): Let `L` be the total character length across `arr`. Hashing and scanning each string take O(L) average time and O(L) space for `freq`.
 * * How it runs:
 * Populates `freq[s]` for all strings in `arr`.
 * Scans `arr` in order, incrementing `i` whenever `freq[s] == 1` and returning `s` once `i == k`.
 * Returns `""` if the loop finishes before reaching `k`.
 */


 


class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string,int> freq;
        for(string s : arr){
            freq[s]++;
        }
        int i = 0;
        for(string s : arr){
            if(freq[s] == 1){
                i++;
                if(i == k){
                    return s ;
                }
            }
        }
        return "";
    }
};
