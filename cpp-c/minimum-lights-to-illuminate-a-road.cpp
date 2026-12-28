/*Leetcode ps-3964. Minimum Lights to Illuminate a Road
You are given an integer array lights of length n, representing positions 0 through n - 1 on a road.

For each position i:

If lights[i] = v, where v > 0, there is a working bulb at position i that illuminates every position from max(0, i - v) to min(n - 1, i + v), inclusive.
If lights[i] = 0, there is no working bulb at position i.
A position is visible if it is illuminated by at least one working bulb.

You may install additional bulbs at any positions. Each additional bulb installed at position j illuminates positions from max(0, j - 1) to min(n - 1, j + 1), inclusive.

Return the minimum number of additional bulbs required to make every position on the road visible.*/



/* Approach - Difference-Array Coverage + Greedy Radius-1 Placement / Minimum Lights to Illuminate Street (Time: O(N), Space: O(N))
 * Marks already-lit intervals `[max(0, i - lights[i]), min(n - 1, i + lights[i])]` via a difference array, computes prefix coverage, and greedily places a new light of effective reach `1` (covering `[i, i + 2]`) at `i + 1` whenever an uncovered index `i` is encountered.
 * * Observation:
 * - The core invariant is Interval-Difference Coverage & Greedy Right-Edge Placement: converting each positive `lights[i]` into a range increment `diff[l]++`, `diff[r + 1]--` reconstructs the exact illumination count of every cell in O(N). When `diff[i] == 0`, placing a light with coverage radius `1` at `i + 1` covers `[i, i + 2]`, so jumping `i += 2` (plus the loop's `i++`, advancing by `3` total) skips all cells already covered by that placement.
 * - (Verify Radius & Bounds Assumptions): Confirm that newly added lights always have radius `1` (not `lights[i]` or a custom value) and that `n >= 0` (guarding `if (n == 0) return 0;` is good practice). Also note `diff` is sized `n + 1`, so `r + 1 <= n` is always in bounds when `r <= n - 1`.
 * - (Optimal Complexity): Building `diff`, taking prefix sums, and scanning `0..n - 1` each take O(N) time with O(N) auxiliary space.
 * * How it runs:
 * Applies difference-array updates for every `lights[i] > 0` over `[max(0, i - lights[i]), min(n - 1, i + lights[i])]`.
 * Accumulates prefix sums in `diff` to obtain per-index coverage counts.
 * Scans `i` from `0` to `n - 1`; on `diff[i] == 0`, increments `ans` and jumps `i += 2` (net `+3` with the `for` increment).
 */


class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n+1,0);

        for(int i=0;i<n;i++){
            if(lights[i] > 0){
                int l = max(0,i-lights[i]);
                int r = min(n-1,i+lights[i]);

                diff[l]++;
                diff[r+1]--;

            }
        }

        for(int i=1;i<n;i++){
            diff[i] += diff[i-1];
        }

        int ans=0;
        for(int i=0;i<n;i++){
            if(diff[i] == 0){
                ans++;
                i += 2;
            }
        }
        return ans;
    }
};
