/*
Codeforces - 1594C. Make Them Equal
Time limit per test: 2 seconds
Memory limit per test: 256 megabytes

Theofanis has a string s_1 s_2 ... s_n and a character c. He wants to make all characters of the string equal to c using the minimum number of operations.
In one operation he can choose a number x (1 <= x <= n) and for every position i, where i is not divisible by x, replace s_i with c.
Find the minimum number of operations required to make all the characters equal to c and the x-s that he should use in his operations.

Input
The first line contains a single integer t (1 <= t <= 10^4) — the number of test cases.
The first line of each test case contains the integer n (3 <= n <= 3 * 10^5) and a lowercase Latin letter c — the length of the string s and the character the resulting string should consist of.
The second line of each test case contains a string s of lowercase Latin letters — the initial string.
It is guaranteed that the sum of n over all test cases does not exceed 3 * 10^5.

Output
For each test case, firstly print one integer m — the minimum number of operations required to make all the characters equal to c.
Next, print m integers x_1, x_2, ..., x_m (1 <= x_j <= n) — the x-s that should be used in the order they are given.
It can be proved that under given constraints, an answer always exists. If there are multiple answers, print any.
*/




/* Approach - Suffix-Half Anchor Check with Coprime Fallback / Equalize All Characters (Time: O(N), Space: O(N))
 * Checks for `0` operations if `s` is already uniform `c`, checks for `1` operation if any 1-based index `i + 1 > n / 2` already holds `c`, and otherwise falls back to `2` operations (`n` and `n - 1`).
 * * Observation:
 * - The core invariant is Suffix-Divisor Coverage (Codeforces 1594C - Make Them Equal): choosing `x` overwrites every 1-based index `j` that is not a multiple of `x`. Any `x > n / 2` has no multiple in `[1..n]` other than `x` itself, so picking `x = i + 1` with `s[i] == c` leaves only `x` untouched in one move.
 * - (Fallback Edge Case): For `n >= 3`, `n` and `n - 1` are coprime and both exceed `1`, so applying `n` fixes `[1..n - 1]` and applying `n - 1` fixes `n` (leaving `n - 1` untouched). Even for `n == 2`, `2` leaves index `2` intact and `1` (if valid in the judge's constraint `1 <= x <= n`) sets both positions.
 * - (Optimal Complexity): Linear scan over `s` runs in O(N) time and O(N) space for the string per test case.
 * * How it runs:
 * Reads `n`, target character `c`, and string `s`, returning `0` if all characters match `c`.
 * Scans `i` from `n / 2` to `n - 1` for `s[i] == c`, printing `1` and `i + 1` on the first match.
 * Falls back to `2` operations with `n` and `n - 1`.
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
    char c;
    cin >> n >> c;

    string s;
    cin >> s;

    //case 0: already all equal to c
    bool all_equal = true;
    for (ll i = 0; i < n; i++) {
        if (s[i] != c) {
            all_equal = false;
            break;
        }
    }
    if (all_equal) {
        cout << 0 << "\n";
        return;
    }

    //case 1: check if any index > n/2 already equals c
    for (ll i = n / 2; i < n; i++) {
        if (s[i] == c) {
            cout << 1 << "\n" << i + 1 << "\n";
            return;
        }
    }

    //case 2: otherwise, n and n - 1 always work (for n >= 3)
    cout << 2 << "\n" << n << " " << n - 1 << "\n";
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
