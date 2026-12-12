/*Leetcode ps -3732. Maximum Product of Three Elements After One Replacement
You are given an integer array nums.
You must replace exactly one element in the array with any integer value in the range [-105, 105] (inclusive).
After performing this single replacement, determine the maximum possible product of any three elements at distinct indices from the modified array.
Return an integer denoting the maximum product achievable.*/



/* Approach - Sorted Extremes Candidate Pair with +/-1e5 Replacement / Maximum Product of Three Elements After One Modification (Time: O(N log N), Space: O(1) auxiliary / O(log N) sort stack)
 * Sorts `nums` and evaluates the two largest values (`nums[n-1] * nums[n-2]`), two smallest values (`nums[0] * nums[1]`), and opposite extremes (`nums[0] * nums[n-1]`) paired with `+/-100000` as the third factor.
 * * Observation:
 * - The core invariant is Extreme-Pair Selection Under Replacement: replacing one element in a 3-element product with a value from `[-10^5, 10^5]` is equivalent to picking two elements from `nums` and multiplying their product by either `+100000` or `-100000` (whichever sign makes the product non-negative and largest). Because `nums` is sorted, the largest positive product of two elements is `max(nums[n-1] * nums[n-2], nums[0] * nums[1])`, and the largest-magnitude negative product of two elements is `nums[0] * nums[n-1]` (when signs differ), which multiplied by `-100000` yields `100000LL * llabs((long long)nums[0] * nums[n-1])`.
 * - (Sign & Literal Hygiene): The two `if (nums[0] == 0)` and `if (nums[n-1] == 0)` branches are redundant because `max({a1, a2, a3})` already covers all sign combinations uniformly (note `nums[0] == 0` in a sorted array means `nums[0] >= 0`, not "all non-positive", and `nums[n-1] == 0` means `nums[n-1] <= 0`). Also, `1e5 * ...` uses floating-point `double` arithmetic before converting to `long long`—use integer constant `100000LL` and `llabs(...)` to keep all arithmetic exact in `long long`.
 * - (Optimal Complexity): Sorting takes O(N log N) time and O(log N) stack space; computing the candidates takes O(1) time and O(1) extra space.
 * * How it runs:
 * Sorts `nums` in non-decreasing order.
 * Computes candidate magnitudes `a1`, `a2`, and `a3` from the top two, bottom two, and outer pair of `nums`.
 * Multiplies the maximum candidate by `100000LL` and returns the result as `long long`.
 */



class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(),nums.end());
        int n = nums.size();
        if(nums[0] == 0){//all no greater than 0
            return (long long)1e5*nums[n-1]*nums[n-2];
        }
        if(nums[n-1] == 0){//all no smaller than 0
            return (long  long )1e5*nums[0]*nums[1];
        }
        //all thre extremes
        long long a1 = abs((long long)nums[n-1]*nums[n-2]);//last 2
        long long a2 = abs((long long)nums[0]*nums[1]);//first 2
        long long a3 = abs((long long)nums[0]*nums[n-1]);//opposite extremes

        return 1e5*max({a1,a2,a3});
    }
};
