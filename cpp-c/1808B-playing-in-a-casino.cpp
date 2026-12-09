/*
Codeforces - 1808B. Playing in a Casino
Time limit per test: 2 seconds
Memory limit per test: 256 megabytes

Galaxy Luck, a well-known casino in the entire solar system, introduces a new card game.

In this game, there is a deck that consists of n cards. Each card has m numbers written on it. Each of the n players receives exactly one card from the deck.

Then all players play with each other in pairs, and each pair of players plays exactly once. Thus, if there are, for example, four players in total, then six games are played: the first against the second, the first against the third, the first against the fourth, the second against the third, the second against the fourth and the third against the fourth.

Each of these games determines the winner in some way, but the rules are quite complicated, so we will not describe them here. All that matters is how many chips are paid out to the winner. Let the first player's card have the numbers a_1, a_2, ..., a_m, and the second player's card — b_1, b_2, ..., b_m. Then the winner of the game gets |a_1 - b_1| + |a_2 - b_2| + ... + |a_m - b_m| chips from the total pot, where |x| denotes the absolute value of x.

To determine the size of the total pot, it is necessary to calculate the winners' total winnings for all games. Since there can be many cards in a deck and many players, you have been assigned to write a program that does all the necessary calculations.

Input
Each test consists of several test cases. The first line contains one integer t (1 <= t <= 1000) — the number of test cases. The description of the test cases follows.

The first line of each test case contains two integers n and m (1 <= n * m <= 3 * 10^5) — the number of cards in the deck and the count of numbers on the one card.

Each of the following n lines of the test case set contains m integers c_{i,j} (1 <= c_{i,j} <= 10^6) — a description of the i-th card.

It is guaranteed that the total n * m in all tests does not exceed 3 * 10^5.

Output
For each test case, print one number — the total amount of winnings from all games.
*/



/* Approach - Matrix Transpose with Independent Column Sorting & Sorted-Order Weight Formula (Time: O(M * N log N), Space: O(M * N))
 * Transposes the `n x m` matrix into `m` column vectors of length `n`, sorts each column independently, and accumulates the exact closed-form contribution `val * (2 * j - n + 1)` for every sorted element at index `j`.
 * * Observation:
 * - The core invariant is pairwise absolute-difference summation over sorted 1D values: for a column of `n` elements sorted in non-decreasing order as `a[0] <= a[1] <= ... <= a[n - 1]`, each `a[j]` appears as the larger element in `j` pairs `(a[j], a[p])` for `p < j` and as the smaller element in `(n - 1 - j)` pairs `(a[q], a[j])` for `q > j`. Summing over all pairs gives `a[j] * j - a[j] * (n - 1 - j) = a[j] * (2 * j - n + 1)`.
 * - (Transpose & Column Independence): Storing input directly into `c[j][i]` transposes the grid on read so each column is contiguous in memory during `sort(c[i].begin(), c[i].end())`, and multiplying by `2LL * j - n + 1` prevents `int` overflow before multiplying by `c[i][j]`.
 * - (Optimal Complexity): Reading and transposing `n x m` elements takes O(N * M), sorting each of the `m` columns of size `n` takes O(M * N log N), and summing takes O(N * M), giving O(M * N log N) time and O(M * N) space for the transposed matrix.
 * * How it runs:
 * Reads `n` and `m`, and populates `c[j][i]` so each row of `c` holds an original column of length `n`.
 * For each column `i` (`0 <= i < m`), sorts `c[i]` and adds `c[i][j] * (2LL * j - n + 1)` across `0 <= j < n` into `sum`.
 * Prints `sum` per test case.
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
    ll n , m ;
    cin >> n >> m;

    vector<vll> c(m,vll(n));

    //store in transpose fn so cna operate on the column directly
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin >> c[j][i];
        }
    }

    // operate column wise indpendently;
    ll sum = 0;

    for(int i=0;i<m;i++){
        sort(c[i].begin() , c[i].end());

        //each element contribution = val*(2*j - n +1) , j is index 

        for(int j=0;j<n;j++){
            sum += c[i][j]*(2LL*j-n+1);
        }
    }
    cout << sum <<"\n";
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
