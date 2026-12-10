/*
Codeforces - 1793C. Dora and Search
Time limit per test: 1 second
Memory limit per test: 256 megabytes

As you know, the girl Dora is always looking for something. This time she was given a permutation, and she wants to find such a subsegment of it that none of the elements at its ends is either the minimum or the maximum of the entire subsegment. More formally, you are asked to find the numbers l and r (1 <= l <= r <= n) such that a_l != min(a_l, a_{l+1}, ..., a_r), a_l != max(a_l, a_{l+1}, ..., a_r) and a_r != min(a_l, a_{l+1}, ..., a_r), a_r != max(a_l, a_{l+1}, ..., a_r).

A permutation of length n is an array consisting of n distinct integers from 1 to n in any order. For example, [2, 3, 1, 5, 4] is a permutation, but [1, 2, 2] is not a permutation (2 occurs twice in the array) and [1, 3, 4] is also not a permutation (n = 3, but 4 is present in the array).

Help Dora find such a subsegment, or tell her that such a subsegment does not exist.

Input
Each test consists of multiple test cases. The first line contains a single integer t (1 <= t <= 10^4) — the number of test cases. Description of the test cases follows.

For each test case, the first line contains one integer n (1 <= n <= 2 * 10^5) — the length of permutation.

The second line contains n distinct integers a_1, a_2, ..., a_n (1 <= a_i <= n) — the elements of permutation.

It is guaranteed that the sum of n over all test cases doesn't exceed 2 * 10^5.

Output
For each test case, output -1 if the desired subsegment does not exist.

Otherwise, output two indexes l, r such that [a_l, a_{l+1}, ..., a_r] satisfies all conditions.

If there are several solutions, then output any of them.
*/



/* Approach - Two-Pointer Boundary Min/Max Trimming / Remaining Extremum-Free Subsegment (Time: O(N), Space: O(1))
 * Maintains active bounds `[l, r]` and current remaining minimum/maximum (`cur_min`, `cur_max`), shrinking from whichever end matches `cur_min` or `cur_max` until a valid non-extremum segment `[l + 1, r + 1]` remains or all elements are consumed (`-1`).
 * * Observation:
 * - The core invariant is Remaining-Range Extremum Monotonicity: at any step, the unexamined elements form contiguous slice `a[l..r]` and contain every remaining value in `[cur_min, cur_max]`. Any element equal to the current minimum or maximum of the remaining set cannot serve as an interior element of a valid non-extremum subarray if stripped from the outer boundary, so advancing `l` or `r` past `cur_min` or `cur_max` narrows the candidate window while keeping `[cur_min, cur_max]` exact.
 * - (Termination & Indexing): When neither `a[l]` nor `a[r]` equals `cur_min` or `cur_max`, `a[l..r]` has neither boundary equal to the current min/max, so printing `l + 1` and `r + 1` returns the 1-based subarray immediately. If the loop finishes with `l > r`, no valid subarray exists and `-1` is printed.
 * - (Optimal Complexity): Each iteration advances either `l` or `r` by `1` across `n` elements, running in strict O(N) time per test case and O(1) auxiliary space beyond the input array.
 * * How it runs:
 * Reads `n` and array `a` of length `n`, initializing `l = 0`, `r = n - 1`, `cur_min = 1`, and `cur_max = n`.
 * While `l <= r`, trims `l` or `r` whenever an endpoint equals `cur_min` (incrementing `cur_min`) or `cur_max` (decrementing `cur_max`).
 * Outputs `(l + 1) " " (r + 1)` on the first non-extremum pair, or `-1` if exhausted.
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
    ll n;
    cin >> n;
    vll a(n);
    for (ll i = 0; i < n; i++) {
        cin >> a[i];
    }

    ll l = 0, r = n - 1;
    ll cur_min = 1, cur_max = n;

    while (l <= r) {
        if (a[l] == cur_min) {
            cur_min++;
            l++;
        } else if (a[l] == cur_max) {
            cur_max--;
            l++;
        } else if (a[r] == cur_min) {
            cur_min++;
            r--;
        } else if (a[r] == cur_max) {
            cur_max--;
            r--;
        } else {
            // Neither a[l] nor a[r] is cur_min or cur_max
            cout << (l + 1) << " " << (r + 1) << '\n';
            return;
        }
    }

    cout << -1 << '\n';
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
