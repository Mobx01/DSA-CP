/*
Codeforces - 1729D. Friends and the Restaurant
Time limit per test: 2 seconds
Memory limit per test: 256 megabytes

A group of n friends decide to go to a restaurant. Each of the friends plans to order meals for x_i burles and has a total of y_i burles (1 <= i <= n).
The friends decide to split their visit to the restaurant into several days. Each day, some group of at least two friends goes to the restaurant. Each of the friends visits the restaurant no more than once (that is, these groups do not intersect). These groups must satisfy the condition that the total budget of each group must be not less than the amount of burles that the friends in the group are going to spend at the restaurant. In other words, the sum of all x_i values in the group must not exceed the sum of y_i values in the group.

What is the maximum number of days friends can visit the restaurant?
For example, let there be n = 6 friends for whom x = [8, 3, 9, 2, 4, 5] and y = [5, 3, 1, 4, 5, 10]. Then:
- first and sixth friends can go to the restaurant on the first day. They will spend 8 + 5 = 13 burles at the restaurant, and their total budget is 5 + 10 = 15 burles. Since 15 >= 13, they can actually form a group.
- friends with indices 2, 4, 5 can form a second group. They will spend 3 + 2 + 4 = 9 burles at the restaurant, and their total budget will be 3 + 4 + 5 = 12 burles (12 >= 9).

It can be shown that they will not be able to form more groups so that each group has at least two friends and each group can pay the bill.
So, the maximum number of groups the friends can split into is 2. Friends will visit the restaurant for a maximum of two days. Note that the 3-rd friend will not visit the restaurant at all.

Output the maximum number of days the friends can visit the restaurant for given n, x and y.

Input
The first line of the input contains an integer t (1 <= t <= 10^4) — the number of test cases in the test.
The descriptions of the test cases follow.
The first line of each test case contains a single integer n (2 <= n <= 10^5) — the number of friends.
The second line of each test case contains exactly n integers x_1, x_2, ..., x_n (1 <= x_i <= 10^9). The value of x_i corresponds to the number of burles that the friend numbered i plans to spend at the restaurant.
The third line of each test case contains exactly n integers y_1, y_2, ..., y_n (1 <= y_i <= 10^9). The value y_i corresponds to the number of burles that the friend numbered i has.
It is guaranteed that the sum of n values over all test cases does not exceed 10^5.

Output
For each test case, print the maximum number of days to visit the restaurant. If friends cannot form even one group to visit the restaurant, print 0.
*/




/* Approach - Sorted Net-Advantage Two-Pointer Pairing / Maximum Balanced Pairs (Time: O(N log N), Space: O(N))
 * Converts each item `i` into its net advantage `prof[i] = b[i] - a[i]`, sorts `prof` in non-decreasing order, and uses two pointers `l` and `r` to greedily pair the smallest remaining element with the largest remaining element whenever `prof[l] + prof[r] >= 0`.
 * * Observation:
 * - The core invariant is Greedy Pair-Sum Maximization on Sorted Differences (Codeforces 1198D / Balanced Team / Pair-advantage style): pairing two distinct indices `(i, j)` gives `b[i] + b[j] >= a[i] + a[j]` iff `(b[i] - a[i]) + (b[j] - a[j]) >= 0`, i.e., `prof[i] + prof[j] >= 0`. After sorting `prof`, if `prof[l] + prof[r] >= 0`, pairing `l` and `r` uses `prof[r]` (the largest available contributor) to rescue `prof[l]` and increments `days`, moving both `l++` and `r--`. If `prof[l] + prof[r] < 0`, `prof[l]` cannot form a non-negative pair even with the largest remaining element `prof[r]`, so `l` can never be paired and advancing `l++` discards it safely.
 * - (I/O & Type Hygiene): Using `'\n'` instead of `endl` avoids repeated stream flushes inside multi-test-case loops (`fast_io`), and `b` is read into a scalar `ll` before computing `b - a[i]` in `long long`, preventing `int` overflow.
 * - (Optimal Complexity): Reading input and computing `prof` takes O(N), sorting `prof` takes O(N log N), and the two-pointer scan takes O(N), giving O(N log N) time and O(N) auxiliary space per test case.
 * * How it runs:
 * Reads `n` and array `a`, then reads each `b` and stores `prof[i] = b - a[i]`.
 * Sorts `prof` and initializes `l = 0`, `r = n - 1`, `days = 0`.
 * While `l < r`, pairs `l` and `r` (`days++`, `l++`, `r--`) if `prof[l] + prof[r] >= 0`, else increments `l++`.
 * Prints `days` for each test case.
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
    ll n ,b;
    cin >> n;
    vll prof(n),a(n);

    for(int i =0;i<n;i++){
        cin >> a[i];
    }

    for(int i=0;i<n;i++){
        cin >> b;
        prof[i] = b - a[i];
    }

    sort(prof.begin(),prof.end());

    int l=0,r=n-1;
    int days=0;

    while (l < r) {
        if (prof[l] + prof[r] >= 0) {
            days++;
            l++;
            r--;
        } else {
            l++;
        }
    }

    cout << days << endl;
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
