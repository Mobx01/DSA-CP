/*
Codeforces - 1679B. Stone Age Problem
Time limit per test: 2 seconds
Memory limit per test: 256 megabytes

Once upon a time Mike and Mike decided to come up with an outstanding problem for some stage of ROI (rare olympiad in informatics). One of them came up with a problem prototype but another stole the idea and proposed that problem for another stage of the same olympiad. Since then the first Mike has been waiting for an opportunity to propose the original idea for some other contest... Mike waited until this moment!
You are given an array a of n integers. You are also given q queries of two types:
- Replace i-th element in the array with integer x.
- Replace each element in the array with integer x.

After performing each query you have to calculate the sum of all elements in the array.

Input
The first line contains two integers n and q (1 <= n, q <= 2 * 10^5) — the number of elements in the array and the number of queries, respectively.
The second line contains n integers a_1, ..., a_n (1 <= a_i <= 10^9) — elements of the array a.
Each of the following q lines contains a description of the corresponding query. Description begins with integer t (t in {1, 2}) which denotes a type of the query:
- If t = 1, then two integers i and x are following (1 <= i <= n, 1 <= x <= 10^9) — position of replaced element and it's new value.
- If t = 2, then integer x is following (1 <= x <= 10^9) — new value of each element in the array.

Output
Print q integers, each on a separate line. In the i-th line print the sum of all elements in the array after performing the first i queries.
*/



/* Approach - Versioned Lazy Global Assignment with Running Sum / Array Set-All & Point-Update Queries (Time: O(N + Q), Space: O(N))
 * Tracks each element as `(value, last_modified_stamp)` alongside a global assignment `(global_val, global_stamp)` so type-2 "set all elements to `val`" queries run in O(1) while maintaining the exact total `sum` in O(1) per query.
 * * Observation:
 * - The core invariant is Timestamped Override Precedence (Codeforces 1690D / ABC196C / Array Set-All style): every element starts at stamp `0`, and `globalVal` starts at stamp `-1` (so initial elements beat the unissued global assignment). On a point update (`x == 1`) at timestamp `it`, the element's effective previous value is `v[ind].F` if `v[ind].S > globalVal.S`, else `globalVal.F`; subtracting that old value and adding `val` keeps `sum` exact in O(1). On a global set (`x == 2`), setting `globalVal = {val, it}` and `sum = val * n` lazily invalidates all earlier per-element timestamps.
 * - (Edge Case Note): If `q` is large and `val * n` can exceed signed 64-bit bounds in some variants, watch for overflow (though standard constraints usually fit in `long long`). Also validate `x == 2` explicitly if input can contain invalid query types.
 * - (Optimal Complexity): Initializing `v` takes O(N) time and O(N) space; each of the `Q` queries runs in O(1) time, giving O(N + Q) time and O(N) auxiliary space.
 * * How it runs:
 * Reads `n`, `q`, and initial array elements into `v[i].F` with timestamp `0`, accumulating `sum`.
 * For query `it` from `1` to `q`: on type `1`, resolves `ind`'s previous value using `v[ind].S > globalVal.S`, updates `sum`, and stamps `v[ind] = {val, it}`; on type `2`, sets `globalVal = {val, it}` and `sum = val * n`.
 * Prints `sum` after each query.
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
    ll n, q;
    cin >> n >> q;

    vector<pll> v(n, {0, 0});
    ll sum = 0;

    for (ll i = 0; i < n; i++) {
        cin >> v[i].F;
        sum += v[i].F;
    }

    pll globalVal = {0, -1};

    for (ll it = 1; it <= q; it++) {
        int x;
        cin >> x;

        if (x == 1) {
            ll ind, val;
            cin >> ind >> val;
            ind--;

            if (v[ind].S > globalVal.S) {
                sum += (val - v[ind].F);
            } else {
                sum += (val - globalVal.F);
            }

            v[ind].F = val;
            v[ind].S = it;
        } else {
            ll val;
            cin >> val;

            globalVal.F = val;
            globalVal.S = it;
            sum = val * n;
        }

        cout << sum << "\n";
    }
}

int main() {
    fast_io;
    int t = 1;
    // cin >> t; // Uncomment if the problem has multiple test cases
    while (t--) {
        solve();
    }
    return 0;
}
