/*Leetcode ps-3842. Toggle Light Bulbs
You are given an array bulbs of integers between 1 and 100.
There are 100 light bulbs numbered from 1 to 100. All of them are switched off initially.
For each element bulbs[i] in the array bulbs:
If the bulbs[i]th light bulb is currently off, switch it on.
Otherwise, switch it off.
Return the list of integers denoting the light bulbs that are on in the end, sorted in ascending order. If no bulb is on, return an empty list.*/



/* Approach - Fixed-Size XOR/Parity Toggle Array & Sorted Index Scan / Toggle Light Bulbs (Time: O(N + K), Space: O(K))
 * Maintains a boolean/integer toggle state for each bulb ID `1..100` (`K = 101`), flips `b[i]` for every occurrence in `bulbs`, and collects all IDs left in state `1` in ascending order.
 * * Observation:
 * - The core invariant is Parity Equivalence & Bucketed Ordering: toggling a bulb an even number of times leaves it OFF (`0`), and an odd number of times leaves it ON (`1`), independent of toggle order. Iterating `i` from `0` to `100` automatically returns the active bulb IDs in sorted order without an extra `sort` pass.
 * - (Bounds & Bitwise Toggle Hygiene): `b` is sized to `101` (valid for `0 <= bulb <= 100`), though if constraints can exceed `100`, sizing dynamically or checking `bulb < b.size()` prevents out-of-bounds writes. `b[i] ^= 1;` (or `vector<uint8_t>`) is slightly cleaner and more compact than a ternary flip.
 * - (Optimal Complexity): Processing `bulbs` takes O(N) time and scanning `b` takes O(K) time (`K = 101` here, so effectively O(N) time and O(1) space for fixed constraints).
 * * How it runs:
 * Initializes `b(101, 0)` representing all bulbs initially OFF.
 * For each `i` in `bulbs`, flips `b[i]` between `0` and `1`.
 * Scans `i` from `0` to `100` and pushes every index with `b[i] == 1` into `ans`.
 */



class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> b(101,0);
        for(int i : bulbs){
            b[i] = b[i] == 1 ? 0 : 1;
        }
        vector<int> ans ;
        for(int i =0;i<101;i++){
            if(b[i] == 1){
                ans.push_back(i);
            }
        }
        return ans;
    }
};
