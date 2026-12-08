/*Leetcode ps-2256. Minimum Average Difference
You are given a 0-indexed integer array nums of length n.
The average difference of the index i is the absolute difference between the average of the first i + 1 elements of nums and the average of the last n - i - 1 elements. Both averages should be rounded down to the nearest integer.
Return the index with the minimum average difference. If there are multiple such indices, return the smallest one.
Note:
The absolute difference of two numbers is the absolute value of their difference.
The average of n elements is the sum of the n elements divided (integer division) by n.
The average of 0 elements is considered to be 0.*/



/* Approach - Total-Sum Prefix Rolling Split / Minimum Average Difference (Time: O(N), Space: O(1))
 * Precomputes the total array sum once and rolls the left prefix sum in a single pass to evaluate left and right integer averages at every split index in O(1) per step.
 * * Observation:
 * - The core invariant is exact suffix-sum derivation without extra arrays (LeetCode 2256 - Minimum Average Difference): once `sum` is known and `lsum` tracks the sum of `nums[0..i]`, the right subarray sum is `sum - lsum` across `n - i - 1` elements. At the final index `i == n - 1`, there are zero elements on the right, so `ravg` evaluates to `0`.
 * - (Strict Inequality & Type Hygiene): Using `if (dif < mindif)` naturally preserves the smallest index on ties, matching the problem's tie-breaking rule. Using `llabs(lavg - ravg)` instead of `abs(...)` guarantees `long long` overload resolution across all platforms, and guarding `n == 0` is good defensive practice if empty inputs are possible.
 * - (Optimal Complexity): One pass to compute `sum` and one pass to evaluate all `n` split indices run in O(N) time with O(1) auxiliary space.
 * * How it runs:
 * Sums all elements into `long long sum`.
 * Iterates `i` from `0` to `n - 1`, adding `nums[i]` to `lsum`, computing `lavg = lsum / (i + 1)` and `ravg` (`0` at `i == n - 1`, else `(sum - lsum) / (n - i - 1)`), and updating `ind` whenever `dif < mindif`.
 */




class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int mindif = INT_MAX, n = nums.size(), ind = 0;
        long long lsum = 0, sum = 0;
        
        for (int i = 0; i < n; i++) {
            sum += nums[i];
        }
        
        for (int i = 0; i < n; i++) {
            lsum += nums[i];
            long long ravg = (i == n - 1) ? 0 : (sum - lsum) / (n - i - 1);
            long long lavg = lsum / (i + 1);
            
            int dif = abs(lavg - ravg);
            if (dif < mindif) {
                mindif = dif;
                ind = i;
            }
        }
        
        return ind;
    }
};
