/*Leetcode ps - 278. First Bad Version
You are a product manager and currently leading a team to develop a new product. Unfortunately, the latest version of your product fails the quality check. Since each version is developed based on the previous version, all the versions after a bad version are also bad.
Suppose you have n versions [1, 2, ..., n] and you want to find out the first bad one, which causes all the following ones to be bad.
You are given an API bool isBadVersion(version) which returns whether version is bad. Implement a function to find the first bad version. You should minimize the number of calls to the API.*/




/* Approach - Lower-Bound Binary Search on Monotonic Predicate / First Bad Version (Time: O(log N), Space: O(1))
 * Searches `[1, n]` for the smallest version `mid` where `isBadVersion(mid)` is `true`, recording `res = mid` and shrinking `r = mid - 1` to find any earlier bad version, or moving `l = mid + 1` when `mid` is still good.
 * * Observation:
 * - The core invariant is Monotonic Predicate Partitioning (LeetCode 278 - First Bad Version): versions are partitioned into `[1, k-1]` (all `false`) and `[k, n]` (all `true`). Using `mid = l + (r - l) / 2` avoids signed 32-bit overflow in `(l + r) / 2` when `n` is near `INT_MAX`.
 * - (Sentinel & Loop Termination): `res` starts at `-1` as a safe fallback if no bad version exists, and because the search space halves each step, the loop terminates with `res` holding the exact first bad version.
 * - (Optimal Complexity): Performs at most `floor(log2(N)) + 1` API calls in O(log N) time with O(1) auxiliary space.
 * * How it runs:
 * Initializes `l = 1`, `r = n`, and `res = -1`.
 * Computes `mid = l + (r - l) / 2`; on `isBadVersion(mid)`, saves `res = mid` and sets `r = mid - 1`, else sets `l = mid + 1`.
 * Returns `res` once `l > r`.
 */




// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int l = 1;
        int r = n;

        int res = -1;
        while(l <= r){
            int mid = l + (r-l)/2;

            if(isBadVersion(mid)){
                res = mid;
                r = mid-1;
            }else{
                l = mid+1;
            }
        }
        return res;
    }
};
