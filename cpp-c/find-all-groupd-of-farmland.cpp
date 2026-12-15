/*Leetcode ps-1992. Find All Groups of Farmland
You are given a 0-indexed m x n binary matrix land where a 0 represents a hectare of forested land and a 1 represents a hectare of farmland.
To keep the land organized, there are designated rectangular areas of hectares that consist entirely of farmland. These rectangular areas are called groups. No two groups are adjacent, meaning farmland in one group is not four-directionally adjacent to another farmland in a different group.
land can be represented by a coordinate system where the top left corner of land is (0, 0) and the bottom right corner of land is (m-1, n-1). Find the coordinates of the top left and bottom right corner of each group of farmland. A group of farmland with a top left corner at (r1, c1) and a bottom right corner at (r2, c2) is represented by the 4-length array [r1, c1, r2, c2].
Return a 2D array containing the 4-length arrays described above for each group of farmland in land. If there are no groups of farmland, return an empty array. You may return the answer in any order.*/



/* Approach - In-Place DFS Connected-Component Bounding Box / Find All Groups of Farmland (Time: O(M * N), Space: O(M * N) worst-case recursion stack)
 * Scans `land` in row-major order and runs 4-directional DFS from each unvisited `1` cell `(i, j)`—which is guaranteed to be the top-left corner `(r1, c1)` of its rectangular farmland group—while marking cells visited in-place (`0`) and tracking the maximum row and column indices `(r2, c2)`.
 * * Observation:
 * - The core invariant is Row-Major Top-Left Corner & Rectangular Bottom-Right Extremum (LeetCode 1992 - Find All Groups of Farmland): because farmland groups are axis-aligned rectangles separated by at least one `0` cell, the first `1` encountered in top-to-bottom, left-to-right order is always the top-left corner `(r1, c1)`. Every cell inside that rectangle is reachable via 4-directional moves, so the maximum `i` and `j` visited across the component give the bottom-right corner `(r2, c2)`.
 * - (In-Place Marking & State Reset): Mutating `land[i][j] = 0` avoids a separate `visited` matrix, though clearing `result.clear()` at the start of `findFarmland` is safer if a single `Solution` instance is reused across test cases.
 * - (Optimal Complexity): Let `M = land.size()` and `N = land[0].size()`. Each cell is entered at most once by the outer scan and once by DFS, giving O(M * N) time and O(M * N) worst-case recursion depth (when the entire grid is `1`s).
 * * How it runs:
 * Iterates `i` from `0` to `m - 1` and `j` from `0` to `n - 1`.
 * On finding `land[i][j] == 1`, sets `r1 = i`, `c1 = j`, initializes `r2 = -1`, `c2 = -1`, runs `dfs` to zero out the connected component and update `r2` and `c2`, and appends `{r1, c1, r2, c2}` to `result`.
 */




class Solution {
public:
    int m,n;
    vector<vector<int>>result;
    vector<vector<int>> directions = {{0,1},{0,-1},{1,0},{-1,0}};
    void dfs(vector<vector<int>>& land, int i,int j,int &r2 , int &c2){
        land[i][j] = 0; //visited
        r2 = max(r2,i);
        c2 = max(c2,j);
        for(auto& dir : directions){
            int i_ = i + dir[0];
            int j_ = j + dir[1];

            if(i_ >=0 && i_ < m && j_ >=0 && j_ < n && land[i_][j_] == 1){
                dfs(land,i_,j_,r2,c2);
            }
        }  
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        m = land.size();
        n = land[0].size();

        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(land[i][j] == 1){
                    int r1 = i;
                    int c1 = j;
                    int r2 = -1;
                    int c2 = -1;

                    dfs(land,i,j,r2,c2);
                    result.push_back({r1,c1,r2,c2});
                }
            }
        }
        return result;
    }
};
