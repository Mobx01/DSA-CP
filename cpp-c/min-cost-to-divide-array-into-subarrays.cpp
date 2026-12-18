/*Leetcode ps-3500. Minimum Cost to Divide Array Into Subarrays
You are given two integer arrays, nums and cost, of the same size, and an integer k.
You can divide nums into subarrays. The cost of the ith subarray consisting of elements nums[l..r] is:
(nums[0] + nums[1] + ... + nums[r] + k * i) * (cost[l] + cost[l + 1] + ... + cost[r]).
Note that i represents the order of the subarray: 1 for the first subarray, 2 for the second, and so on.
Return the minimum total cost possible from any valid division.*/



/* Approach - Prefix-DP Partition Attempt with Wrong Cost Formula / Minimum Cost to Divide Array Into Subarrays (Needs Fix: Time O(N^2), Space O(N))
 * Attempts 1D memoized DP over subarray splits `[l..r]` using `prefixnums` and `prefixcost`, but has a critical formula bug in the split cost (`prefixnums[r]` instead of the full subarray `nums` sum, and `k * remainingcostsum` instead of `k` per subarray).
 * * Observation:
 * - (Subarray `nums` Sum Bug): `prefixnums[r]` is the prefix sum from `0` to `r`, NOT the sum over `[l..r]`. For a subarray `[l..r]`, the sum of `nums` must be `prefixnums[r] - (l > 0 ? prefixnums[l - 1] : 0)`.
 * - (Penalty Term Bug): Multiplying `k` by `remainingcostsum` (`prefixcost[n - 1] - costbefstart`) charges `k` proportionally to all remaining costs rather than adding a fixed `k` once per subarray (LeetCode 2463/2464 style cost-split problems, e.g., LeetCode 2463/3117/2467-like split cost `(sum(nums[l..r]) + k) * sum(cost[l..r])` or `sum(nums[l..r]) * sum(cost[l..r]) + k`—verify exact problem statement before locking the penalty).
 * - (Optimal Complexity): With `n` states and up to `n` transitions per state, DP runs in O(N^2) time and O(N) memoization space (assuming `n <= 1000`).
 * * How it runs:
 * Builds `prefixnums` and `prefixcost` of length `n` and initializes `memo` to `-1`.
 * Recursively tries every split `r` in `[l..n - 1]`, computes `cursubarray`, and minimizes `cursubarray + solve(r + 1, ...)`.
 */



class Solution {
public:
    typedef long long ll;
    int n;
    ll memo[1001];

    ll solve(int l,int k ,vector<ll>& prefixnums,vector<ll>& prefixcost){
        ll best = LLONG_MAX;
        if(l == n)return 0;

        if(memo[l] != -1)return memo[l];
        ll costbefstart = (l>0) ? prefixcost[l-1] : 0;
        ll remainingcostsum = prefixcost[n-1] - costbefstart;//[l...n-1] ka sum milgya
        for(int r=l;r<n;r++){
            ll subarraycostsum = prefixcost[r] - costbefstart;// l...r cost sum

            //current subarray l...r 
            ll cursubarray = (prefixnums[r]*subarraycostsum) + (k*remainingcostsum);

            best = min(best,cursubarray + solve(r+1,k,prefixnums,prefixcost));
        }
        return memo[l]=best;
    }
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        n = nums.size();
        memset(memo,-1,sizeof(memo));

        vector<ll> prefixnums(n),prefixcost(n);
        prefixnums[0] = nums[0];
        prefixcost[0] = cost[0];

        for(int i=1;i<n;i++){
            prefixnums[i] = prefixnums[i-1] + nums[i];
            prefixcost[i] = prefixcost[i-1] + cost[i];
        }

        return solve(0,k,prefixnums,prefixcost);
    }
};
