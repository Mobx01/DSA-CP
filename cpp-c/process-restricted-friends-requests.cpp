/*Leetcode ps-2076. Process Restricted Friend Requests
You are given an integer n indicating the number of people in a network. Each person is labeled from 0 to n - 1.
You are also given a 0-indexed 2D integer array restrictions, where restrictions[i] = [xi, yi] means that person xi and person yi cannot become friends, either directly or indirectly through other people.
Initially, no one is friends with each other. You are given a list of friend requests as a 0-indexed 2D integer array requests, where requests[j] = [uj, vj] is a friend request between person uj and person vj.
A friend request is successful if uj and vj can be friends. Each friend request is processed in the given order (i.e., requests[j] occurs before requests[j + 1]), and upon a successful request, uj and vj become direct friends for all future friend requests.
Return a boolean array result, where each result[j] is true if the jth friend request is successful or false if it is not.

Note: If uj and vj are already direct friends, the request is still successful.*/




/* Approach - Disjoint Set Union (DSU) with Restriction Pair Validation / Process Restricted Friend Requests (Time: O(Q * R * alpha(N)), Space: O(N))
 * Basically, we completely annihilate brute-force graph connectivity re-traversal by aggressively tracking friend groups in a Disjoint Set Union with path compression and union by rank, checking each restriction pair against the two candidate components before merging!
 * * Observation: 
 * - The absolute core of this architecture is the Component-Pair Restriction Invariant (LeetCode 2076 - Process Restricted Friend Requests)! Merging component `root_u` and component `root_v` creates an indirect friendship between every node in `root_u` and every node in `root_v`. A restriction `(x, y)` is violated if and only if their current roots `(root_x, root_y)` equal `(root_u, root_v)` or `(root_v, root_u)`.
 * - (Short-Circuit & Pre-Reserved Output): Skipping the restriction scan when `root_u == root_v` avoids wasted work on already-connected pairs, and `ans.reserve(requests.size())` prevents repeated vector reallocations.
 * - (Optimal Complexity): Let `N` be the number of people, `R` be the number of restrictions, and `Q` be the number of requests. Each `find` and `unite` runs in amortized inverse-Ackermann time, denoted as alpha(N) (effectively constant, less than 5 for any realistic input), giving O(Q * R * alpha(N)) time and O(N) auxiliary space.
 * * How it runs:
 * First, we initialize a `DSU` of size `n` with `iota` parent pointers and zero ranks.
 * For each request `(u, v)`, we find `root_u` and `root_v`. If they differ, we scan `restrictions` and set `can_unite = false` if any restricted pair maps to `{root_u, root_v}` in either order.
 * Finally, if allowed, we unite `root_u` and `root_v` and record `can_unite` in `ans`.
 */




class DSU {
private:
    vector<int> parent;
    vector<int> rank; // Or use 'size' for Union by Size

public:
    // Initialize n elements (0 to n-1), each in its own set
    DSU(int n) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0); // Sets parent[i] = i
        rank.assign(n, 0);
    }

    // Find with Path Compression
    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]); // Flattens the tree
    }

    // Union by Rank
    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);

        // Already in the same set
        if (root_i == root_j)
            return false;

        // Attach smaller rank tree under root of higher rank tree
        if (rank[root_i] < rank[root_j]) {
            parent[root_i] = root_j;
        } else if (rank[root_i] > rank[root_j]) {
            parent[root_j] = root_i;
        } else {
            parent[root_j] = root_i;
            rank[root_i]++;
        }
        return true; // Successfully merged
    }
};



class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU frnd(n);
        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& rq : requests) {
            int root_u = frnd.find(rq[0]);
            int root_v = frnd.find(rq[1]);
            bool can_unite = true;

            //only check restrictions if they aren't already in the same friend group
            if (root_u != root_v) {
                for (const auto& res : restrictions) {
                    int root_x = frnd.find(res[0]);
                    int root_y = frnd.find(res[1]);

                    //if merging root_u and root_v connects root_x and root_y, block the request
                    if ((root_x == root_u && root_y == root_v) || 
                        (root_x == root_v && root_y == root_u)) {
                        can_unite = false;
                        break;
                    }
                }
            }

            if (can_unite) {
                frnd.unite(root_u, root_v);
            }
            ans.push_back(can_unite);
        }

        return ans;
    }
};
