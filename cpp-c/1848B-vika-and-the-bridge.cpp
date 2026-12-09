/*
Codeforces - 1848B. Vika and the Bridge
Time limit per test: 1 second
Memory limit per test: 256 megabytes

In the summer, Vika likes to visit her country house. There is everything for relaxation: comfortable swings, bicycles, and a river.

There is a wooden bridge over the river, consisting of n planks. It is quite old and unattractive, so Vika decided to paint it. And in the shed, they just found cans of paint of k colors.

After painting each plank in one of k colors, Vika was about to go swinging to take a break from work. However, she realized that the house was on the other side of the river, and the paint had not yet completely dried, so she could not walk on the bridge yet.

In order not to spoil the appearance of the bridge, Vika decided that she would still walk on it, but only stepping on planks of the same color. Otherwise, a small layer of paint on her sole will spoil the plank of another color. Vika also has a little paint left, but it will only be enough to repaint one plank of the bridge.

Now Vika is standing on the ground in front of the first plank. To walk across the bridge, she will choose some planks of the same color (after repainting), which have numbers 1 <= i_1 < i_2 < ... < i_m <= n (planks are numbered from 1 from left to right). Then Vika will have to cross i_1 - 1, i_2 - i_1 - 1, i_3 - i_2 - 1, ..., i_m - i_{m-1} - 1, n - i_m planks as a result of each of m + 1 steps.

Since Vika is afraid of falling, she does not want to take too long steps. Help her and tell her the minimum possible maximum number of planks she will have to cross in one step, if she can repaint one (or zero) plank a different color while crossing the bridge.

Input
Each test consists of multiple test cases. The first line contains a single integer t (1 <= t <= 10^4) — the number of test cases. The description of the test cases follows.

The first line of each test case contains two integers n and k (1 <= k <= n <= 2 * 10^5) — the number of planks in the bridge and the number of different colors of paint.

The second line of each test case contains n integers c_1, c_2, c_3, ..., c_n (1 <= c_i <= k) — the colors in which Vika painted the planks of the bridge.

It is guaranteed that the sum of n over all test cases does not exceed 2 * 10^5.

Output
For each test case, output a single integer — the minimum possible maximum number of planks that Vika will have to step over in one step.
*/




/* Approach - Per-Color Gap Tracking with Single-Repaint Split / Minimum Maximum Gap After One Repaint (Time: O(N + K), Space: O(N + K))
 * Groups 1-indexed plank positions by color, computes all gap lengths between consecutive occurrences of a color (including leading and trailing spans), and evaluates repainting one plank to bisect the largest gap.
 * * Observation:
 * - The core invariant is gap-bisection minimization per color: for a fixed target color, the uncolored spans before the first occurrence (`ind[0] - 1`), between consecutive occurrences (`ind[i] - ind[i - 1] - 1`), and after the last occurrence (`n - ind.back()`) define the step lengths needed. Repainting one plank inside the largest gap of length `max1` splits it into two segments whose maximum possible length is `max1 / 2` (integer floor division), while any untouched second-largest gap `max2` remains unchanged. Thus the best maximum gap achievable for that color is `max(max2, max1 / 2)`.
 * - (Edge Case & Type Hygiene): If a color never appears (`col[color].empty()`), skipping it avoids out-of-bounds indexing on `ind[0]`. Using `ll` (`long long`) throughout prevents overflow on larger `n` and `k`, and initializing `mindif = n` provides a safe upper bound. Note that `for (int t = 1; ...)` in `main()` is fine for small `t`, though `int` vs `ll` on `n` and `k` is already handled cleanly.
 * - (Optimal Complexity): Grouping positions takes O(N) time and O(N + K) space, and iterating over all `k` colors inspects each position index once across all colors, giving O(N + K) time and O(N + K) auxiliary space per test case.
 * * How it runs:
 * Reads `n`, `k`, and plank colors `c[0..n-1]`, storing 1-based indices per color in `col[color]`.
 * For each non-empty color, tracks the two largest gap lengths (`max1` and `max2`) across leading, interior, and trailing gaps.
 * Updates `mindif = min(mindif, max(max2, max1 / 2))` across all colors and outputs `mindif`.
 */




#include <bits/stdc++.h>
using namespace std;

#define fast_io ios_base::sync_with_stdio(false); cin.tie(NULL);
#define ll long long
#define pb push_back

typedef vector<ll> vll;

void solve() {
    ll n, k;
    cin >> n >> k;

    vll c(n);
    for (int i = 0; i < n; i++) {
        cin >> c[i];
    }

    vector<vll> col(k + 1);
    for (int i = 0; i < n; i++) {
        col[c[i]].pb(i + 1); // 1-indexed positions
    }

    ll mindif = n; // worst-case upper bound is stepping over all n planks

    for (ll color = 1; color <= k; color++) {
        if (col[color].empty()) continue;

        const vll &ind = col[color];
        ll max1 = 0, max2 = 0;

        auto add_gap = [&](ll g) {
            if (g >= max1) {
                max2 = max1;
                max1 = g;
            } else if (g > max2) {
                max2 = g;
            }
        };

        // planks stepped over before first, between, and after last plank
        add_gap(ind[0] - 1);
        for (int i = 1; i < (int)ind.size(); i++) {
            add_gap(ind[i] - ind[i - 1] - 1);
        }
        add_gap(n - ind.back());

        // repainting one plank splits the largest gap into floor(max1 / 2)
        ll best_for_color = max(max2, max1 / 2);
        mindif = min(mindif, best_for_color);
    }

    cout << mindif << '\n';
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
