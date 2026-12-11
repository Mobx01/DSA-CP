/*
Codeforces - 1742E. Scuza
Time limit per test: 3 seconds
Memory limit per test: 256 megabytes

Timur has a stairway with n steps. The i-th step is a_i meters higher than its predecessor. The first step is a_1 meters higher than the ground, and the ground starts at 0 meters.

Timur has q questions, each denoted by an integer k_1, ..., k_q. For each question k_i, you have to print the maximum possible height Timur can achieve by climbing the steps if his legs are of length k_i. Timur can only climb the j-th step if his legs are of length at least a_j. In other words, k_i >= a_j for each step j climbed.

Note that you should answer each question independently.

Input
The first line contains a single integer t (1 <= t <= 100) — the number of test cases.

The first line of each test case contains two integers n, q (1 <= n, q <= 2 * 10^5) — the number of steps and the number of questions, respectively.

The second line of each test case contains n integers (1 <= a_i <= 10^9) — the height of the steps.

The third line of each test case contains q integers (0 <= k_i <= 10^9) — the numbers for each question.

It is guaranteed that the sum of n does not exceed 2 * 10^5, and the sum of q does not exceed 2 * 10^5.

Output
For each test case, output a single line containing q integers, the answer for each question.

Please note, that the answer for some questions won't fit into 32-bit integer type, so you should use at least 64-bit integer type in your programming language (like long long for C++).
*/



/* Approach - Prefix Max Monotonicity with Binary Search & Prefix Sum / Maximum Prefix Sum Under Step Threshold (Time: O((N + Q) log N), Space: O(N))
 * Precomputes prefix sums (`psum`) and non-decreasing prefix maximums (`pmax`), then uses `upper_bound` on `pmax` for each query `k[i]` to find the longest prefix whose maximum element is at most `k[i]` and outputs its sum in O(log N) per query.
 * * Observation:
 * - The core invariant is Prefix-Maximum Monotonicity: because `pmax[r] = max(a[0..r-1])` is non-decreasing as `r` increases, the condition `max(a[0..r-1]) <= k` holds over a prefix of indices `[1..idx]`. `upper_bound(pmax.begin() + 1, pmax.end(), k[i])` finds the first 1-based prefix index `pos` where `pmax[pos] > k[i]`, so subtracting `1` (`idx = pos - 1`) gives the exact count `idx` (`0 <= idx <= n`) of leading elements with prefix max less than or equal to `k[i]`.
 * - (Zero-Init Caveat on Negative Arrays): `pmax` is initialized with `0`. If all elements of `a` are negative (for example, `a = [-5, -2]`) and `k[i] = -3`, `pmax` holds `[0, -5, -2]`—making `pmax` non-monotonic around the initial `0`! Using `LLONG_MIN` as `pmax[0]` (or sorting offline queries if `a` can be negative) preserves monotonicity across all integer arrays.
 * - (Optimal Complexity): Building `psum` and `pmax` takes O(N) time and O(N) space; answering `Q` queries with `upper_bound` takes O(Q log N) time and O(1) per-query space, yielding O((N + Q) log N) time and O(N) auxiliary space.
 * * How it runs:
 * Reads `n`, `q`, array `a`, and queries `k`.
 * Builds 1-indexed `psum[i]` and `pmax[i]` for `1 <= i <= n`.
 * For each query `k[i]`, finds `idx` via `upper_bound` on `pmax[1..n]` and prints `psum[idx]`.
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
    ll n,q;
    cin >> n >> q;

    vll a(n),k(q);
    for(int i=0;i<n;i++)cin>>a[i];
    for(int i=0;i<q;i++)cin>>k[i];

    vll psum(n+1,0),pmax(n+1,0);

    for(int i=1;i<=n;i++){
        psum[i] = psum[i-1] + a[i-1];
        pmax[i] = max(pmax[i-1],a[i-1]);
    }
    for(int i=0;i<q;i++){
        int idx = upper_bound(pmax.begin()+1,pmax.end(),k[i]) - pmax.begin()-1;
        cout << psum[idx] << " " ;
    }
    cout << "\n";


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
