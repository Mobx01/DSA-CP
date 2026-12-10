/*Leetcode ps-2295. Replace Elements in an Array
You are given a 0-indexed array nums that consists of n distinct positive integers. Apply m operations to this array, where in the ith operation you replace the number operations[i][0] with operations[i][1].
It is guaranteed that in the ith operation:
operations[i][0] exists in nums.
operations[i][1] does not exist in nums.
Return the array obtained after applying all the operations.*/



/* Approach - Direct-Addressed Value-to-Index Table with Index-Sorted Reconstruction / Replace Elements in an Array (Time: O(N + M + V + N log N), Space: O(V + N))
 * Maps each value to its current array index in a flat lookup table `val` of size `1e6 + 1`, reassigns indices in O(1) across `operations`, then collects `(index, value)` pairs and sorts by index to reconstruct the final array.
 * * Observation: 
 * - The core invariant is Position Preservation Under Value Reassignment (LeetCode 2295 - Replace Elements in an Array): because elements in `nums` are distinct and each replacement maps an existing value `old` to a distinct new value `nw`, the element at index `ind` simply changes its value from `old` to `nw` without moving positions. Moving `ind = val[old]`, resetting `val[old] = -1`, and setting `val[nw] = ind` updates the mapping in O(1).
 * - (Direct Reconstruction Shortcut): Instead of scanning all `1e6 + 1` slots and sorting `arr` of size `N` in O(N log N), you can allocate `vector<int> ans(n)` directly and place `ans[val[x]] = x` for every `x` where `val[x] != -1`—or iterate `nums` and look up the final value—achieving strict O(N + M + V) time without sorting.
 * - (Optimal Complexity): Let `N = nums.size()`, `M = operations.size()`, and `V = 1e6 + 1` (max value domain). With sorting on `arr`, time is O(N + M + V + N log N) and auxiliary space is O(V + N); placing directly into `ans[ind]` tightens time to O(N + M + V).
 * * How it runs:
 * Initializes `val` of size `1e6 + 1` with `-1` and records `val[nums[i]] = i`.
 * For each `[old, nw]` in `operations`, transfers index `ind = val[old]` to `val[nw]` and marks `val[old] = -1`.
 * Collects active `{val[i], i}` pairs, sorts by index, and extracts `.second` into `ans`.
 */


class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        vector<int> val(1e6+1,-1);//index-value , value-index of value
        for(int i=0;i<n;i++){
            val[nums[i]] = i;
        }

        for(auto& v : operations){
            int old = v[0],nw=v[1];
            int ind = val[old];
            val[old]=-1;
            val[nw] = ind;
        }

        vector<pair<int,int>>arr; // {ind,val}

        for(int i =0;i<1e6+1;i++){
            if(val[i] != -1) arr.push_back({val[i],i});
        }
        sort(arr.begin(),arr.end());
        vector<int> ans;
        for(auto& v : arr){
            ans.push_back(v.second);
        }
        return ans;
    }
};



/* Approach - Hash-Map Value-to-Index Tracking with In-Place Reconstruction / Replace Elements in an Array (Time: O(N + M) average, Space: O(N))
 * Stores each value's current index in an `unordered_map` (`val -> idx`), reassigns `idx` from `oldv` to `newv` across all operations in average O(1) per step, and writes final values directly back into `nums`.
 * * Observation: 
 * - The core invariant is Position Preservation Under Hash Rebinding (LeetCode 2295 - Replace Elements in an Array): because values in `nums` are distinct and every replacement updates an active value to a new distinct value, transferring `idx = ind[oldv]` to `ind[newv]` (and erasing `oldv`) keeps `idx` tied to the exact slot in `nums` without sorting or scanning an unused value range.
 * - (Unbounded Domain & In-Place Update): Unlike a fixed `1e6 + 1` array, `unordered_map` handles arbitrary integer ranges (`-10^9` to `10^9`) and writes directly into `nums[idx]` at the end, avoiding extra output allocation and sorting overhead.
 * - (Optimal Complexity): Let `N = nums.size()` and `M = operations.size()`. Building `ind`, applying `M` updates, and writing `N` values back into `nums` run in O(N + M) average time (O(N * M) worst case on hash collisions) with O(N) auxiliary space.
 * * How it runs:
 * Populates `ind[nums[i]] = i` for `0 <= i < n`.
 * For each `[oldv, newv]` in `operations`, reads `idx = ind[oldv]`, erases `oldv`, and sets `ind[newv] = idx`.
 * Iterates `{val, idx}` in `ind`, sets `nums[idx] = val`, and returns `nums`.
 */

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int,int> ind; // val -> ind
        int n = nums.size();
        for(int i=0;i<n;i++){
            ind[nums[i]] = i;
        }
        for(auto& op : operations){
            int oldv = op[0],newv=op[1];
            int idx = ind[oldv];
            ind.erase(oldv);
            ind[newv] = idx;
        }
        for(auto& v : ind){
            int idx = v.second,val=v.first;
            nums[idx] = val;
        }
        return nums;
    }
};
