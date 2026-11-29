/*Leetcode ps-3411. Maximum Subarray With Equal Products
You are given an array of positive integers nums.
An array arr is called product equivalent if prod(arr) == lcm(arr) * gcd(arr), where:

prod(arr) is the product of all elements of arr.
gcd(arr) is the GCD of all elements of arr.
lcm(arr) is the LCM of all elements of arr.
Return the length of the longest product equivalent subarray of nums.*/



/* Approach - Bounded Subarray Product with GCD-LCM Equality Check / Maximum Subarray With Equal Products (Time: O(N^3) current, O(N^2) with incremental update, Space: O(1))
 * Evaluates candidate subarrays `[i..j]` to find the longest subarray where the product of elements equals `gcd * lcm`, pruning branches that exceed the safe product bound `LIMIT`.
 * * Observation:
 * - The core invariant is that `prod == gcd * lcm` holds on a subarray iff all elements in the subarray are pairwise coprime (share no common prime factor across any pair). Because elements in the problem are small (`1..10`), any valid subarray's product is tightly bounded (`<= 210` for pairwise coprime numbers up to 10), making `LIMIT = 25200` a safe cap against overflow and dead-end growth.
 * - (Redundant Loop & Early Break): Inside `for (int j = i; j < n; j++)`, looping `k` from `i` to `j` recomputes `prod`, `g`, and `l` from scratch each time, and `if (prod > LIMIT)` only breaks the `k` loop rather than stopping `j` for the current `i`.
 * - (Optimal Complexity): With the nested `k` loop, worst-case time is O(N^3) (though bounded by small subarray lengths where `prod <= LIMIT`). Updating `prod`, `g`, and `l` incrementally in the `j` loop and breaking out of `j` when `prod > LIMIT` reduces this to O(N^2) worst case with O(1) auxiliary space.
 * * How it runs:
 * For each starting index `i`, we expand right endpoint `j` and accumulate `prod`, `g`, and `l` across `[i..j]`.
 * If `prod` exceeds `LIMIT`, we mark the subarray invalid; otherwise, when `prod == g * l`, we update `ans = max(ans, j - i + 1)`.
 */



class Solution {
public:
    int maxLength(vector<int>& nums) {
        int n = nums.size();
        const long long LIMIT = 25200;   // lcm(1..10) * 10, no valid product can exceed this
        int ans = 1;

        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                long long prod = 1, g = 0, l = 1;
                bool ok = true;

                for (int k = i; k <= j; k++) {
                    prod *= nums[k];
                    if (prod > LIMIT) { ok = false; break; }
                    g = gcd(g, (long long) nums[k]);
                    l = lcm(l, (long long) nums[k]);
                }

                if (ok && prod == g * l) ans = max(ans, j - i + 1);
            }
        }

        return ans;
    }
};
