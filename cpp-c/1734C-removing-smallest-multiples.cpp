/*
Codeforces - 1734C. Removing Smallest Multiples
Time limit per test: 2 seconds
Memory limit per test: 256 megabytes

You are given a set S, which contains the first n positive integers: 1, 2, ..., n.
You can perform the following operation on S any number of times (possibly zero):
- Choose a positive integer k where 1 <= k <= n, such that there exists a multiple of k in S. Then, delete the smallest multiple of k from S. This operation requires a cost of k.

You are given a set T, which is a subset of S. Find the minimum possible total cost of operations such that S would be transformed into T. We can show that such a transformation is always possible.

Input
The first line of the input contains a single integer t (1 <= t <= 10000) — the number of test cases. The description of the test cases follows.
The first line contains a single positive integer n (1 <= n <= 10^6).
The second line of each test case contains a binary string of length n, describing the set T. The i-th character of the string is '1' if and only if i is an element of T, and '0' otherwise.
It is guaranteed that the sum of n over all test cases does not exceed 10^6.

Output
For each test case, output one non-negative integer — the minimum possible total cost of operations such that S would be transformed into T.
*/



/* Approach - Harmonic Multiple Sweeping with Obstacle Break / Minimum Total Cost to Erase All Zeros (Time: O(N log N), Space: O(N))
 * Iterates step size `k` from `1` to `n` and sweeps multiples `m = k, 2k, 3k, ...` up to `n`, marking unremoved `'0'` positions (`s[m - 1] == '0'`) as erased at cost `k` and stopping a sweep immediately upon hitting a `'1'` obstacle.
 * * Observation:
 * - The core invariant is Harmonic Step Coverage with Monotonic Obstacle Blocking (Codeforces 1738B / Prefix-Suffix Zero-Removal harmonic style): checking `k` in increasing order `1..n` ensures any `'0'` at 1-based index `m` is removed at the smallest valid divisor `k` that reaches `m` without crossing a `'1'`. Once multiple `m` has `s[m - 1] == '1'`, no jump of size `k` can step past that blocked cell (`break`), so scanning further multiples of `k` is unnecessary.
 * - (Unremoved Zero Check): Marking `removed[m] = true` only when `!removed[m] && s[m - 1] == '0'` guarantees each zero index is paid for once at its minimum reachable step `k`. (If `s[m - 1] == '1'`, `removed[m]` stays `false`, which is harmless since `'1'` cells are never counted in `cost`).
 * - (Optimal Complexity): Across `k = 1..n`, the inner loop executes `n / k` steps per `k`, summing to `n * H_n = O(N log N)` operations per test case with O(N) space for `removed`.
 * * How it runs:
 * Reads `n` and binary string `s` of length `n`, initializing `removed` of size `n + 1` to `false` and `cost = 0`.
 * For each `k` from `1` to `n`, steps `m` by `k`: breaks if `s[m - 1] == '1'`, else if `!removed[m]`, sets `removed[m] = true` and adds `k` to `cost`.
 * Prints `cost` for each test case.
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
    string s ; 
    cin >> s;

    vector<bool> removed(n+1,false);
    ll cost = 0;
    for(int k= 1; k<=n;k++){//all possible k
        for(int m = k;m <=n;m+=k){//multiples of k
            if(s[m-1] == '1'){//cant remove further than this
                break;    
            }
            if(!removed[m]){
                removed[m] = true;
                cost += k;
            }
        }
    }
    
    cout << cost << "\n";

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
