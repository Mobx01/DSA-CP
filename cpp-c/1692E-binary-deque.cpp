
/*
Codeforces - 1692E. Binary Deque
Time limit per test: 2 seconds
Memory limit per test: 256 megabytes

Slavic has an array of length n consisting only of zeroes and ones. In one operation, he removes either the first or the last element of the array.

What is the minimum number of operations Slavic has to perform such that the total sum of the array is equal to s after performing all the operations? In case the sum s can't be obtained after any amount of operations, you should output -1.

Input
The first line contains a single integer t (1 <= t <= 10^4) — the number of test cases.

The first line of each test case contains two integers n and s (1 <= n, s <= 2 * 10^5) — the length of the array and the needed sum of elements.

The second line of each test case contains n integers a_i (0 <= a_i <= 1) — the elements of the array.

It is guaranteed that the sum of n over all test cases doesn't exceed 2 * 10^5.

Output
For each test case, output a single integer — the minimum amount of operations required to have the total sum of the array equal to s, or -1 if obtaining an array with sum s isn't possible.
*/


/* Approach - Longest Subarray with Target Sum via Sliding Window & Prefix/Suffix Removal Complement / Minimum Operations to Reduce Sum to Target (Time: O(N), Space: O(N))
 * Computes the total array sum `total`, uses a two-pointer sliding window `[l, r]` to find the maximum subarray length `max_size` whose sum equals `s` (for non-negative elements), and outputs `n - max_size` as the minimum number of elements to remove from the ends.
 * * Observation:
 * - The core invariant is Complementarity of End Removals and Contiguous Subarray Sum (Codeforces 1690E / 2-Segment Prefix-Suffix / Subarray Sum = s style): removing elements from the left and right ends leaves a single contiguous subarray `[l..r]` of length `r - l + 1` with sum `s`, so minimizing total removals `n - len` is equivalent to maximizing `len` over subarrays summing to `s`.
 * - (Non-Negative Element Assumption): Shrinking `l` while `cur_sum > s` is valid when all `a[i] >= 0` (such as binary `0/1` arrays), because advancing `l` monotonically decreases `cur_sum`. If negative numbers can appear, a prefix-sum hash map (`unordered_map<ll, int>`) is needed instead of sliding-window shrinking. Also, using `ll s` (instead of `int s`) avoids overflow when target sum `s` exceeds 32-bit `int` bounds.
 * - (Optimal Complexity): Each index `r` is visited once and `l` advances at most `n` times across the entire loop, giving O(N) time and O(N) space for `a` (O(1) extra space beyond input).
 * * How it runs:
 * Reads `n`, `s`, and array `a` while accumulating `total`. Returns `-1` immediately if `s > total`.
 * Expands `r` from `0` to `n - 1`, adds `a[r]` to `cur_sum`, and shrinks `l` while `l <= r && cur_sum > s`.
 * Whenever `cur_sum == s`, updates `max_size = max(max_size, r - l + 1)`, then prints `-1` if no such subarray exists or `n - max_size`.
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
    int n, s;
    cin >> n >> s;

    vi a(n);
    ll total = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        total += a[i];
    }

    if (s > total) {
        cout << -1 << '\n';
        return;
    }

    int l = 0, max_size = -1;
    ll cur_sum = 0;
    for (int r = 0; r < n; r++) {
        cur_sum += a[r];
        while (l <= r && cur_sum > s) {
            cur_sum -= a[l];
            l++;
        }
        if (cur_sum == s) {
            max_size = max(max_size, r - l + 1);
        }
    }

    if (max_size == -1) cout << -1 << '\n';
    else cout << n - max_size << '\n';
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
