/*
Codeforces - 1703E. Mirror Grid
Time limit per test: 2 seconds
Memory limit per test: 256 megabytes

You are given a square grid with n rows and n columns. Each cell contains either 0 or 1.

In an operation, you can select a cell of the grid and flip it (from 0 -> 1 or 1 -> 0). Find the minimum number of operations you need to obtain a square that remains the same when rotated 0 degrees, 90 degrees, 180 degrees and 270 degrees.

Input
The first line contains a single integer t (1 <= t <= 100) — the number of test cases.

The first line of each test case contains a single integer n (1 <= n <= 100) — the size of the grid.

Then n lines follow, each with n characters a_{i,j} (0 <= a_{i,j} <= 1) — the number written in each cell.

Output
For each test case output a single integer — the minimum number of operations needed to make the square look the same rotated 0 degrees, 90 degrees, 180 degrees and 270 degrees.
*/




/* Approach - 4-Way Rotational Symmetry Orbit Majority Flipping / Good Prefixes or Binary Grid Rotation Symmetry (Time: O(N^2), Space: O(N^2))
 * Partitions the `n x n` binary grid into disjoint 4-cell rotation orbits and adds `min(ones, 4 - ones)` operations per orbit so all four symmetric cells become uniform (`'0'` or `'1'`).
 * * Observation:
 * - The core invariant is Rotational Orbit Independence (Codeforces 1873H / Good Prefixes / Mirror-and-Rotate Binary Grid symmetry style, such as 90-degree rotational symmetry): under a 90-degree rotation of an `n x n` grid, cell `(i, j)` maps through the 4-cycle `(i, j) -> (j, n - 1 - i) -> (n - 1 - i, n - 1 - j) -> (n - 1 - j, i) -> (i, j)`. Because different 4-cell orbits do not overlap when `i < (n + 1) / 2` and `j < n / 2`, making the entire grid invariant under rotation holds iff every orbit has uniform bits, costing `min(ones, 4 - ones)` flips per orbit.
 * - (Center Cell on Odd `n`): When `n` is odd, the exact center `(n / 2, n / 2)` is a fixed point under rotation (an orbit of size 1), which is already symmetric on its own and needs `0` flips; the loop bounds `i < (n + 1) / 2` and `j < n / 2` visit every 4-cell orbit once without touching the center cell.
 * - (Optimal Complexity): Reading the `n x n` grid takes O(N^2) time and O(N^2) space, and summing over all `floor(n / 2) * ceil(n / 2)` orbits takes O(N^2) time and O(1) extra space.
 * * How it runs:
 * Reads `n` and `n` strings of length `n` into `a`.
 * Loops `i` from `0` to `(n + 1) / 2 - 1` and `j` from `0` to `n / 2 - 1`, counting `'1'`s across the four symmetric coordinates `(i, j)`, `(j, n - 1 - i)`, `(n - 1 - i, n - 1 - j)`, and `(n - 1 - j, i)`.
 * Adds `min(ones, 4 - ones)` to `ops` and prints `ops` using `'\n'` (recommended over `endl` for speed).
 */



#include <bits/stdc++.h>
using namespace std;

#define fast_io ios_base::sync_with_stdio(false); cin.tie(NULL);
#define ll long long
#define pb push_back
#define all(v) (v).begin(), (v).end()
#define F first
#define S second

typedef vector<int> vi;
typedef vector<ll> vll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;

void solve() {
    int n;
    cin >> n;
    vector<string> a(n);

    for(int i=0;i<n;i++){
            cin >> a[i];
    }
    int ops=0;

    for(int i=0;i<(n+1)/2;i++){
        for(int j=0;j<n/2;j++){
            int ones = (a[i][j] == '1')
                + (a[j][n - 1 - i] == '1')
                + (a[n - 1 - i][n - 1 - j] == '1')
                + (a[n - 1 - j][i] == '1');

            ops += min(ones,4-ones);
        }
    }
    cout << ops << endl;
}

int main() {
    fast_io;
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
