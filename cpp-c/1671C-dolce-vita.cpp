/*
Codeforces - 1671C. Dolce Vita
Time limit per test: 2 seconds
Memory limit per test: 256 megabytes

Turbulent times are coming, so you decided to buy sugar in advance. There are n shops around that sell sugar: the i-th shop sells one pack of sugar for a_i coins, but only one pack to one customer each day. So in order to buy several packs, you need to visit several shops.

Another problem is that prices are increasing each day: during the first day the cost is a_i, during the second day cost is a_i + 1, during the third day — a_i + 2 and so on for each shop i.

On the contrary, your everyday budget is only x coins. In other words, each day you go and buy as many packs as possible with total cost not exceeding x. Note that if you don't spend some amount of coins during a day, you can't use these coins during the next days.

Eventually, the cost for each pack will exceed x, and you won't be able to buy even a single pack. So, how many packs will you be able to buy till that moment in total?

Input
The first line contains a single integer t (1 <= t <= 1000) — the number of test cases. Next t cases follow.

The first line of each test case contains two integers n and x (1 <= n <= 2 * 10^5; 1 <= x <= 10^9) — the number of shops and your everyday budget.

The second line of each test case contains n integers a_1, a_2, ..., a_n (1 <= a_i <= 10^9) — the initial cost of one pack in each shop.

It's guaranteed that the total sum of n doesn't exceed 2 * 10^5.

Output
For each test case, print one integer — the total number of packs you will be able to buy until prices exceed your everyday budget.
*/



/* Approach - Sorted Prefix-Sum Greedy Buying Across Days / Tanya and Candies or Buying Shovels / Codeforces 1873E (Building an Aquarium) or CF 1791G2 / CF 1690 / CF Buying Items With Budget `x` (Time: O(N log N), Space: O(N))
 * Sorts item costs in ascending order, computes prefix sums, and iterates `i` from `n - 1` down to `0` to greedily buy as many `days` of the cheapest `i + 1` items as budget `x` allows while tracking cumulative daily price inflation (`day`).
 * * Observation:
 * - The core invariant is Monotonic Prefix Cost with Uniform Daily Increment (Codeforces-style daily-increase shopping problem): on `day` past days, each of the `i + 1` cheapest items has increased by `day`, so buying all `i + 1` once costs `a[i] + (i + 1) * day`. If `cur <= x`, every additional day on this prefix adds `(i + 1)` to the cost, so `days = (x - cur) / (i + 1) + 1` is the exact number of additional days we can buy the full prefix `0..i` before moving to a smaller prefix.
 * - (Verify Problem Semantics): Confirm whether buying `k` items on a single day must all be distinct/prefix-aligned and whether `a[i]` increases by `+1` globally every day (as assumed by `(i + 1) * day`). Also note `fast_io` and `'\n'` are already in place, and `a` uses `long long` (`vll`), protecting prefix sums from 32-bit overflow.
 * - (Optimal Complexity): Sorting dominates at O(N log N) time; prefix sums and the reverse greedy scan each take O(N) time with O(N) array storage (O(1) extra beyond `a`).
 * * How it runs:
 * Reads `n`, budget `x`, and `n` costs into `a`, sorts `a`, and converts `a` into in-place prefix sums.
 * Scans `i` from `n - 1` down to `0`, computes `cur = a[i] + (i + 1) * day`, and when `cur <= x`, adds `days = (x - cur) / (i + 1) + 1` days worth of purchases (`days * (i + 1)`) and increments `day`.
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
    ll x;
    cin >> n >> x;
    vll a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    sort(a.begin(), a.end());
    for (int i = 1; i < n; i++) {
        a[i] += a[i - 1];
    }

    ll ans = 0, day = 0;
    for (int i = n - 1; i >= 0; i--) {
        ll cur = a[i] + (i + 1) * day;
        if (cur <= x) {
            ll days = (x - cur) / (i + 1) + 1;
            ans += days * (i + 1);
            day += days;
        }
    }

    cout << ans << '\n';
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
