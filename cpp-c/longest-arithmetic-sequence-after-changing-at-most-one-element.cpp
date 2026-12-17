/*Leetcode ps - 3872. Longest Arithmetic Sequence After Changing At Most One Element
You are given an integer array nums.
A subarray is arithmetic if the difference between consecutive elements in the subarray is constant.
You can replace at most one element in nums with any integer. Then, you select an arithmetic subarray from nums.
Return an integer denoting the maximum length of the arithmetic subarray you can select.*/




/* Approach - Run-Length Arithmetic Streak + Center-Bridge Expansion / Longest Arithmetic Subarray After Changing At Most One Element (Time: O(N^2) worst case on equal/alternating differences, Space: O(1))
 * Tracks maximal arithmetic progression streaks (`len`) and single-element extensions (`min(n, len + 1)`), then tests each index `i` (`1 <= i < n - 1`) as a replacement bridge between `nums[i - 1]` and `nums[i + 1]` by expanding left and right while adjacent differences match `d = (nums[i + 1] - nums[i - 1]) / 2`.
 * * Observation:
 * - The core invariant is Common-Difference Bridge & Symmetric Expansion: replacing `nums[i]` with `nums[i - 1] + d` makes `(nums[i - 1], new_nums[i], nums[i + 1])` a three-term arithmetic progression with common difference `d` whenever `nums[i + 1] - nums[i - 1]` is even (`gap % 2 == 0`). Counting consecutive elements to the left of `i` (`left`) and right of `i` (`right`) with difference `d` gives a valid arithmetic subarray of length `left + 1 + right` centered across the modified slot `i`.
 * - (Overflow & Edge Cases): Computing `long long gap = (long long)nums[i + 1] - nums[i - 1]` prevents 32-bit signed integer overflow when `nums` values are near `INT_MIN`/`INT_MAX` (and similarly `1LL * nums[i] - nums[i - 1]` when comparing differences). Also ensure `n >= 2` (`if (n <= 2) return n;`).
 * - (Complexity): While `len` updates run in O(N), expanding `left` and `right` from every middle index `i` can take O(N^2) in the worst case (e.g., all equal elements where every `i` expands across the whole array), using O(1) auxiliary space.
 * * How it runs:
 * Initializes `len = 2` and `res = 2`, scanning `i` from `2` to `n - 1` to extend or reset arithmetic runs and record `min(n, len + 1)`.
 * Scans `i` from `1` to `n - 2`: if `nums[i + 1] - nums[i - 1]` is even and `nums[i] != nums[i - 1] + d`, expands `left` leftward and `right` rightward while differences equal `d`, updating `res = max(res, left + 1 + right)`.
 */



class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int len =2;//a subarray with length 2 is always in ap
        int res =2,n=nums.size();
        for(int i = 2;i<n;i++){
            if(nums[i]-nums[i-1] == nums[i-1] - nums[i-2]){
                len++;
            }else{
                len =2; // reset the subarray
            }
            res = max(res,min(n,len+1));//we can always increase the size by 1 by replacing 1 elemtnt but cant exceed the size of array
        }

        //merge subarrays if possible
        for(int i=1;i+1<n;i++){
            int gap = nums[i+1]-nums[i-1];
            if(gap%2 != 0){
                continue; //cant merge this two subarray because no possbile d can be selected
            }
            int d = gap/2;
            if(nums[i] == nums[i-1]+d){
                continue; //no need for replacement
            }
            //check how many elements follow the common difference d in both direction

            int left =1;
            for(int j=i-1;j >= 1 && nums[j] - nums[j-1] == d;j--){
                left++;
            }
            int right =1;
            for(int j=i+1;j+1 < n && nums[j+1] - nums[j] == d;j++){
                right++;
            }

            res = max(res,left+1+right);
        }
        return res;
    }
};
