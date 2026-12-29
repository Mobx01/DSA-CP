/*Leetcode ps-3530. Maximum Profit from Valid Topological Order in DAG
You are given a Directed Acyclic Graph (DAG) with n nodes labeled from 0 to n - 1, represented by a 2D array edges, where edges[i] = [ui, vi] indicates a directed edge from node ui to vi. Each node has an associated score given in an array score, where score[i] represents the score of node i.
You must process the nodes in a valid topological order. Each node is assigned a 1-based position in the processing order.
The profit is calculated by summing up the product of each node's score and its position in the ordering.
Return the maximum possible profit achievable with an optimal topological order.
A topological order of a DAG is a linear ordering of its nodes such that for every directed edge u → v, node u comes before v in the ordering.*/



/* Approach - Bitmask Topological DP with Prerequisite Masks / Maximum Profit in DAG with Position Weights (Time: O(2^N * N), Space: O(2^N))
 * Encodes directed prerequisites as bitmasks (`prereq[v] |= (1 << u)`) and runs memoized bitmask DP over subsets `mask` of completed nodes, multiplying each eligible node's `score[i]` by its 1-based completion order `pos = popcount(mask) + 1`.
 * * Observation:
 * - The core invariant is Subset-Closure Prerequisite Check (LeetCode 3514 / DAG bitmask scheduling style): a node `i` is unlockable at state `mask` iff `i` is not yet in `mask` and `(mask & prereq[i]) == prereq[i]`. Because every valid ordering is a topological sort, `popcount(mask) + 1` uniquely determines the exact step number for the next chosen node.
 * - (Overflow & Cycle Semantics): `score[i] * pos + nextProfit` can overflow 32-bit `int` on larger constraints—prefer `long long` for `memo` and `best` when scores or `n` are large. Also check the problem spec for cyclic/impossible graphs: returning `0` on `INT_MIN` masks invalid states that might expect `-1` or an impossible sentinel.
 * - (Optimal Complexity): There are `2^N` masks with up to `N` transitions each, giving O(2^N * N) time and O(2^N) memoization space (assuming `N` fits comfortably in bitmask limits, typically `N <= 20`).
 * * How it runs:
 * Builds `prereq[v]` for all edges `u -> v` and initializes `memo` of size `1 << n` to `-1`.
 * Recursively tries every unvisited `i` whose `prereq[i]` is a subset of `mask`, accumulates `score[i] * pos + nextProfit`, and stores the optimum in `memo[mask]`.
 */




class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prereq(n, 0);
        for (const auto& e : edges) {
            int u = e[0], v = e[1];
            prereq[v] |= (1 << u);
        }

        int fullMask = (1 << n) - 1;
        vector<int> memo(1 << n, -1);

        auto solve = [&](auto& self, int mask) -> int {
            if (mask == fullMask) return 0;
            if (memo[mask] != -1) return memo[mask];

            int pos = __builtin_popcount(mask) + 1;
            int best = INT_MIN;

            for (int i = 0; i < n; i++) {
                if ((mask & (1 << i)) == 0 && (mask & prereq[i]) == prereq[i]) {
                    int nextProfit = self(self, mask | (1 << i));
                    if (nextProfit != INT_MIN) {
                        best = max(best, score[i] * pos + nextProfit);
                    }
                }
            }

            return memo[mask] = best;
        };

        int ans = solve(solve, 0);
        return ans == INT_MIN ? 0 : ans;
    }
};
