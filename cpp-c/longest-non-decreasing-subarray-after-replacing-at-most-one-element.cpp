/*Leetcode ps-3738. Longest Non-Decreasing Subarray After Replacing at Most One Element
You are given an integer array nums.
You are allowed to replace at most one element in the array with any other integer value of your choice.
Return the length of the longest non-decreasing subarray that can be obtained after performing at most one replacement.
An array is said to be non-decreasing if each element is greater than or equal to its previous one (if it exists).*/



/* Approach - Non-Decreasing Run Compression with Single-Element Bridge Check / Maximum Non-Decreasing Subarray After Modifying One Element (Needs Fix: Time O(N), Space O(1))
 * Splits `nums` into maximal non-decreasing runs `[i..j]` of length `len`, updates `res` for extending a run by 1 via modifying a neighbor, and checks whether modifying a single element between the previous run and current run merges them into a non-decreasing subarray of length `prevlength + len`.
 * * Observation:
 * - (Bridge Element Index Error): When the previous run ended at `prev_end = i - 1` and the current run starts at `i`, there is a single boundary element `nums[i - 1]` separating the two runs (or `nums[i]` at the start of the current run). The condition `if (i >= 2)` skips `i == 1`, where `prevlength` is already non-zero (`nums[0..0]` has length `1` and `i = 1` starts the second run), and `nums[i - 2] <= nums[i]` checks `nums[-1]` when `i == 1`—which is out of bounds (`i - 2 == -1`). When `i >= 2`, the element just before the current run is `nums[i - 1]`, and the element just before that is `nums[i - 2]`: modifying `nums[i - 1]` to sit in `[nums[i - 2], nums[i]]` bridges the two runs iff `nums[i - 2] <= nums[i]` (which already requires `i >= 2`).
 * - (Second Bridge Condition Bug): `currchange` checks `(i + 1 < n) && (nums[i - 1] <= nums[i + 1])` as a condition for merging `prev` and `curr`, even when `nums[i]` is the element being modified: modifying `nums[i]` to sit between `nums[i - 1]` (end of previous run) and `nums[i + 1]` (next element of current run, when `len == 1` or `i + 1 < n` and `nums[i - 1] <= nums[i + 1]`) only bridges the runs if `len > 1` or `i + 1 < n` and `nums[i - 1] <= nums[i + 1]`—specifically, if `len == 1` (so the current run is just `[i..i]`), replacing `nums[i]` bridges `prev` (`...nums[i-1]`) to `nums[i+1]` iff `i + 1 < n && nums[i - 1] <= nums[i + 1]`, giving length `prevlength + 1` (`= prevlength + len`). If `len > 1` (current run is `[i..j]` with `j > i`), replacing `nums[i]` bridges `prev` (`...nums[i-1]`) to `nums[i+1]` iff `nums[i - 1] <= nums[i + 1]`, giving `prevlength + len`. Also, if two runs are separated by a single element `nums[k]` where `nums[k-1] > nums[k]` and `nums[k] > nums[k+1]`, modifying `nums[k]` to any value in `[nums[k-1], nums[k+1]]` (when `nums[k-1] <= nums[k+1]`) merges both runs into length `prevlength + 1 + next_len`!
 * - (Optimal Complexity): Each index is visited once across the outer and inner loops in O(N) time and O(1) auxiliary space.
 * * How it runs:
 * Scans maximal non-decreasing segments `[i..j]` of length `len`.
 * Updates `res = max(res, min(len + 1, n))` for extending a run by 1 via modifying an adjacent element.
 * Evaluates bridge conditions between the previous run and current run (`i >= 2` for `nums[i - 2] <= nums[i]`, and bounds-safe checks for `i - 1` and `i + 1`).
 */



class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n=nums.size();
       int prevlength=0;
       int res=1;
       int i=0;
       while(i<n){
        int j=i;
        while(j+1<n && nums[j]<=nums[j+1])
            j++;
            int len=j-i+1;
           // case 1 - increase by 1
            res=max(res,min(len+1,n));
        
       // case 2->explore merging (replace nums[i-1]->x)
       if(i>=2){
       bool changeleft=(nums[i-2]<=nums[i]) ;
      // (replace nums[i]->x)
       bool currchange=(i+1<n) && (nums[i-1]<=nums[i+1]);
       if(changeleft || currchange){
        res=max(res,prevlength+len);
       }
    }
        prevlength=len;
       i=j+1;
       }
       return res;
      

    }
};
