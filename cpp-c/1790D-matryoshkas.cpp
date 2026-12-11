/*
Codeforces - 1790D. Matryoshkas
Time limit per test: 2 seconds
Memory limit per test: 256 megabytes

Matryoshka is a wooden toy in the form of a painted doll, inside which you can put a similar doll of a smaller size.
A set of nesting dolls contains one or more nesting dolls, their sizes are consecutive positive integers. Thus, a set of nesting dolls is described by two numbers: s — the size of a smallest nesting doll in a set and m — the number of dolls in a set. In other words, the set contains sizes of s, s + 1, ..., s + m - 1 for some integer s and m (s, m > 0).

You had one or more sets of nesting dolls. Recently, you found that someone mixed all your sets in one and recorded a sequence of doll sizes — integers a_1, a_2, ..., a_n.
You do not remember how many sets you had, so you want to find the minimum number of sets that you could initially have.
For example, if a given sequence is a = [2, 2, 3, 4, 3, 1]. Initially, there could be 2 sets:
- the first set consisting of 4 nesting dolls with sizes [1, 2, 3, 4];
- a second set consisting of 2 nesting dolls with sizes [2, 3].

According to a given sequence of sizes of nesting dolls a_1, a_2, ..., a_n, determine the minimum number of nesting dolls that can make this sequence.
Each set is completely used, so all its nesting dolls are used. Each element of a given sequence must correspond to exactly one doll from some set.

Input
The first line of input data contains a single integer t (1 <= t <= 10^4) — the number of test cases.
The description of the test cases follows.
The first line of each test case contains one integer n (1 <= n <= 2 * 10^5) — the total number of matryoshkas that were in all sets.
The second line of each test case contains n integers a_1, a_2, ..., a_n (1 <= a_i <= 10^9) — the sizes of the matryoshkas.
It is guaranteed that the sum of values of n over all test cases does not exceed 2 * 10^5.

Output
For each test case, print one integer k — the minimum possible number of matryoshkas set
*/




/* Approach - Sorted Frequency Chain Extension / Minimum Number of Sets or Chains (Time: O(U log U + N), Space: O(U))
 * Counts occurrences of each value in a sorted `map<int, int> freq` and extends consecutive-value chains (`val == prev_val + 1`) greedily, opening new chains only for surplus copies (`cnt > prev_cnt`) or after a value gap (`val != prev_val + 1`).
 * * Observation:
 * - The core invariant is Consecutive-Value Chain Carryover: let `U` be the number of distinct values and `N` be the array length. Each value `val` appearing `cnt` times can continue up to `min(cnt, prev_cnt)` existing chains of size `val - 1` whenever `val == prev_val + 1`. Any extra occurrences `cnt - prev_cnt` (when `cnt > prev_cnt`) must start brand-new chains, while any non-consecutive jump (`val != prev_val + 1`) breaks continuity with prior chains so all `cnt` occurrences start fresh chains.
 * - (Unordered Alternative): Since `std::map` iterates keys in ascending order, checking `val == prev_val + 1` is exact; if values are bounded or unordered lookup is used with sorting of distinct keys, time remains O(U log U + N) with O(U) space.
 * - (Optimal Complexity): Inserting `N` elements into `freq` and scanning `U` distinct keys takes O(N log U) worst-case (O(U log U + N) in terms of distinct keys `U` and size `N`) time and O(U) space.
 * * How it runs:
 * Reads `n` elements and builds frequency map `freq` ordered by ascending value.
 * Iterates `(val, cnt)` in `freq`: if `val == prev_val + 1` and `cnt > prev_cnt`, adds `cnt - prev_cnt` to `ans`; otherwise (when `val != prev_val + 1`), adds `cnt` to `ans`.
 * Updates `prev_val = val` and `prev_cnt = cnt`, then prints `ans`.
 */




#include <bits/stdc++.h>
using namespace std;

#define fast_io ios_base::sync_with_stdio(false); cin.tie(NULL);

void solve() {
    int n;
    cin >> n;

    map<int, int> freq;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        freq[x]++;
    }

    long long ans = 0;
    int prev_val = 0;
    int prev_cnt = 0;

    for (auto &[val, cnt] : freq) {
        if (val == prev_val + 1) {
            if (cnt > prev_cnt) {
                ans += (cnt - prev_cnt);
            }
        } else {
            // Gap in sizes: no set of size (val - 1) exists to extend
            ans += cnt;
        }
        prev_val = val;
        prev_cnt = cnt;
    }

    cout << ans << '\n';
}

int main() {
    fast_io;
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
