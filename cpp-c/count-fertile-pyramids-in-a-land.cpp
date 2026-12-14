/*Leetcode ps-2088. Count Fertile Pyramids in a Land
A farmer has a rectangular grid of land with m rows and n columns that can be divided into unit cells. Each cell is either fertile (represented by a 1) or barren (represented by a 0). All cells outside the grid are considered barren.
A pyramidal plot of land can be defined as a set of cells with the following criteria:
The number of cells in the set has to be greater than 1 and all cells must be fertile.
The apex of a pyramid is the topmost cell of the pyramid. The height of a pyramid is the number of rows it covers. Let (r, c) be the apex of the pyramid, and its height be h. Then, the plot comprises of cells (i, j) where r <= i <= r + h - 1 and c - (i - r) <= j <= c + (i - r).
An inverse pyramidal plot of land can be defined as a set of cells with similar criteria:
The number of cells in the set has to be greater than 1 and all cells must be fertile.
The apex of an inverse pyramid is the bottommost cell of the inverse pyramid. The height of an inverse pyramid is the number of rows it covers. Let (r, c) be the apex of the pyramid, and its height be h. Then, the plot comprises of cells (i, j) where r - h + 1 <= i <= r and c - (r - i) <= j <= c + (r - i).
Some examples of valid and invalid pyramidal (and inverse pyramidal) plots are shown below. Black cells indicate fertile cells.

Given a 0-indexed m x n binary matrix grid representing the farmland, return the total number of pyramidal and inverse pyramidal plots that can be found in grid.*/



/* Approach - Row-Reversal with 2D DP Over Inverted & Upright Pyramids / Count Fertile Pyramids in a Land (Time: O(R * C), Space: O(R * C))
 * Computes the number of valid inverted pyramids by DP across rows, flips `grid` vertically with `std::reverse` to turn upright pyramids into inverted ones, and runs the same DP again to sum both counts.
 * * Observation:
 * - The core invariant is Vertical Symmetry via Grid Reversal (LeetCode 2088 - Count Fertile Pyramids in a Land): reversing the row order of `grid` maps an upright pyramid of height `h` directly into an inverted pyramid of height `h` (and vice versa). Thus a single DP routine handles both orientations without duplicating recurrence logic.
 * - (DP State & Recurrence): For a cell `(i, j)` with `grid[i][j] == 1` and `grid[i - 1][j] == 1`, the maximum inverted-pyramid depth extending upward from `(i, j)` is bounded by the valid side depths `grid[i - 1][j - 1]` and `grid[i - 1][j + 1]` plus `1` (`min(grid[i - 1][j - 1], grid[i - 1][j + 1]) + 1`). A cell of value `1` with no side extensions represents height `0` (not a pyramid), so adding `grid[i][j] - 1` counts all pyramids of height `>= 1` anchored at `(i, j)`.
 * - (Space & Edge-Case Refinements): Passing `grid` by value copies the matrix each call (`O(R * C)` space); passing `vector<vector<int>>&` and reversing back after the second pass keeps extra space at `O(1)`. Guarding `if (rows < 2 || col < 3) return 0;` also avoids out-of-bounds loop behavior on narrow or single-row grids.
 * - (Optimal Complexity): Let `R = grid.size()` and `C = grid[0].size()`. Each of the two passes visits `O(R * C)` cells in `O(1)` per cell, giving O(R * C) time and O(R * C) space as written (O(1) auxiliary space if in-place with reverse-restore).
 * * How it runs:
 * `countinvertedpyramid` scans `i` from `1` to `rows - 1` and `j` from `1` to `col - 2`, updating `grid[i][j]` when both `grid[i][j]` and `grid[i - 1][j]` are non-zero and accumulating `grid[i][j] - 1`.
 * `countPyramids` sums the inverted-pyramid count, reverses `grid` along its rows, and adds the count for the flipped grid.
 */



class Solution {
public:
    int countinvertedpyramid(vector<vector<int>> grid){
        int rows = grid.size();
        int col = grid[0].size();

        int result=0;
        for(int i=1;i<rows;i++){
            for(int j=1;j<col-1;j++){
                if(grid[i][j] && grid[i-1][j]){
                    grid[i][j] = min(grid[i-1][j-1],grid[i-1][j+1]) + 1;
                    result += (grid[i][j] -1);
                }
            }
        }
        return result;
    }
    int countPyramids(vector<vector<int>>& grid) {
        int result = countinvertedpyramid(grid);
        reverse(begin(grid),end(grid));
        result += countinvertedpyramid(grid);
        return result;
    }
};
