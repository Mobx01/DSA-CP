/*Leetcode ps-2086. Minimum Number of Food Buckets to Feed the Hamsters
You are given a 0-indexed string hamsters where hamsters[i] is either:

'H' indicating that there is a hamster at index i, or
'.' indicating that index i is empty.
You will add some number of food buckets at the empty indices in order to feed the hamsters. A hamster can be fed if there is at least one food bucket to its left or to its right. More formally, a hamster at index i can be fed if you place a food bucket at index i - 1 and/or at index i + 1.

Return the minimum number of food buckets you should place at empty indices to feed all the hamsters or -1 if it is impossible to feed all of them.*/



/* Approach - Right-Greedy Bucket Placement with Three-Slot Skip / Minimum Number of Food Buckets to Feed Hamsters (Time: O(N), Space: O(1))
 * Greedily places a food bucket to the right of each `'H'` whenever possible so it can also feed a subsequent `'H'` at index `i + 2`, jumping `i += 3` in a single scan.
 * * Observation:
 * - The core invariant is right-greedy coverage (LeetCode 2086 - Minimum Number of Food Buckets to Feed the Hamsters): when `hamsters[i] == 'H'`, placing a bucket at `i + 1` covers both `i` and potentially `i + 2` (if `hamsters[i + 2] == 'H'`). After placing a bucket at `i + 1`, index `i` is fed and `i + 1` holds a bucket; if `i + 2` also has `'H'`, it is already fed by that bucket at `i + 1`, so jumping `i += 3` skips the entire covered triple `[i, i+1, i+2]` cleanly.
 * - (Fallback & Impossibility Guard): If `i + 1` is out of bounds or not `'.'`, we fall back to placing a bucket at `i - 1` (if `i - 1 >= 0 && hamsters[i - 1] == '.'`) and advance `i++` since no future hamster can use index `i - 1`. If neither adjacent slot has `'.'`, hamster `i` cannot be fed, so return `-1`.
 * - (Optimal Complexity): Each index is visited at most once across the `while (i < n)` loop, giving O(N) time and O(1) auxiliary space.
 * * How it runs:
 * Scans `i` from `0` to `n - 1`. At `'H'`, prefers `i + 1 == '.'` (increments `cnt`, sets `i += 3`), else checks `i - 1 == '.'` (increments `cnt`, sets `i++`), else returns `-1`.
 */



class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.length();

        int i =0,cnt=0;

        while(i<n){
            if(hamsters[i] == 'H'){
                if(i+1 < n && hamsters[i+1] == '.'){
                    cnt++;
                    i+=3;
                }else if(i-1 >= 0 && hamsters[i-1] == '.' ){
                    cnt++;
                    i++;
                }else{
                    return -1;
                }
            }else{
                i++;
            }
        }
        return cnt;
    }
};
