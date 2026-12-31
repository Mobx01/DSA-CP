/*Leetcode ps -1791. Find Center of Star Graph
There is an undirected star graph consisting of n nodes labeled from 1 to n. A star graph is a graph where there is one center node and exactly n - 1 edges that connect the center node with every other node.
You are given a 2D integer array edges where each edges[i] = [ui, vi] indicates that there is an edge between the nodes ui and vi. Return the center of the given star graph.*/



/* Approach - Degree Counting with Max-Degree Lookup / Find Center of Star Graph (Time: O(E), Space: O(E))
 * Computes the degree of every 1-based node across `edges` and returns the node index with the maximum degree.
 * * Observation:
 * - The core invariant is Star-Center Degree Dominance (LeetCode 1791 - Find Center of Star Graph): a star graph with `n` nodes (`n = edges.size() + 1`) has a single center connected to all `n - 1` other nodes, while every leaf has degree `1`. Sizing `deg` to `edges.size() + 2` comfortably covers 1-based indices up to `n`.
 * - (Faster O(1) Alternative): Because every edge in a star graph is incident to the center, you don't even need a degree array—returning `edges[0][0]` if it appears in `edges[1]` else `edges[0][1]` answers in O(1) time and O(1) space.
 * - (Optimal Complexity): Counting degrees and taking `max_element` run in O(E) time and O(E) space; for `n >= 3` this is optimal up to constants, though the two-edge check improves both time and space to O(1).
 * * How it runs:
 * Allocates `deg` of size `edges.size() + 2` initialized to `0`.
 * Increments `deg[v[0]]` and `deg[v[1]]` for each edge `v`.
 * Returns the index of the maximum element in `deg` via `max_element`.
 */



class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int n = edges.size()+2;
        vector<int> deg(n,0);
        for(vector<int> & v : edges){
            deg[v[0]]++;
            deg[v[1]]++;
        }
        return max_element(deg.begin(),deg.end()) - deg.begin();
    }
};
