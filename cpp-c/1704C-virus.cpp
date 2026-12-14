/*
Codeforces - 1704C. Virus
Time limit per test: 1 second
Memory limit per test: 256 megabytes

There are n houses numbered from 1 to n on a circle. For each 1 <= i <= n - 1, house i and house i + 1 are neighbours; additionally, house n and house 1 are also neighbours.
Initially, m of these n houses are infected by a deadly virus. Each morning, Cirno can choose a house which is uninfected and protect the house from being infected permanently.
Every day, the following things happen in order:
- Cirno chooses an uninfected house, and protect it permanently.
- All uninfected, unprotected houses which have at least one infected neighbor become infected.

Cirno wants to stop the virus from spreading. Find the minimum number of houses that will be infected in the end, if she optimally choose the houses to protect.
Note that every day Cirno always chooses a house to protect before the virus spreads. Also, a protected house will not be infected forever.

Input
The input consists of multiple test cases. The first line contains a single integer t (1 <= t <= 10^4) — the number of test cases. Description of test cases follows.
The first line of each test case consists of two positive integers n, m (5 <= n <= 10^9, 1 <= m <= min(n, 10^5)) — the number of houses on the circle, and the number of houses that are initially infected.
The second line of each test case consists of m distinct positive integers a_1, a_2, ..., a_m (1 <= a_i <= n) — the indices of the houses infected initially.
It is guaranteed that the sum of m over all test cases does not exceed 10^5.

Output
For each test case, output an integer on a separate line, which is the minimum number of infected houses in the end.
*/




/* Approach - Circular Gap Greedy Simulation with Buggy Multi-Day Save Formula / Virus on a Circular Array (Needs Fix: Time O(M log M), Space O(M))
 * Reads `m` infected positions, sorts `a`, collects positive interior and circular wrap-around gaps, sorts gaps descending, and greedily processes larger gaps first—but the `else` branch for `rem >= 3` still miscounts saved houses and elapsed days.
 * * Observation:
 * - (Fixed Input & Sorting): Reading up to `m` elements (`for (int i = 0; i < m; i++)`) and sorting `a` with `sort(all(a))` now compute interior gaps `a[i + 1] - a[i] - 1` and wrap gap `(n - a[m - 1]) + (a[0] - 1)` accurately.
 * - (Remaining Bug in `rem >= 3` Branch): After `days` days have passed, `rem = g - 2 * days` houses in the gap remain uninfected. Each day we spend protecting a block of length `rem`, infection advances by 1 house from the unprotected end while we protect 1 house from the other end (`2` houses consumed per day). So protecting a remaining segment of size `rem` takes `d = (rem + 1) / 2` days and saves `saved += (rem == 1 ? 1 : rem - 1)`? Wait: carefully check exact dynamics!
 *   - Suppose a block of `k` uninfected houses sits between two infected endpoints (`rem = k`). Each day, 1 house is protected on one side and 1 house gets infected on the other side:
 *     * If `rem == 1`: day 1 protects the 1 house (`saved += 1`, `days += 1`).
 *     * If `rem == 2`: day 1 protects 1 house and 1 gets infected (`saved += 1`, `days += 1`).
 *     * If `rem == 3`: day 1 protects 1 house and 1 gets infected (1 left); day 2 protects the last 1 (`saved += 2`, `days += 2`, i.e., `rem - 1` saved in `2` days).
 *     * If `rem == 4`: day 1 protects 1, 1 infected (2 left); day 2 protects 1, 1 infected (0 left!) -> total `saved += 2` (`rem - 2`), NOT `rem - 1`, in `2` days!
 *     In general, each full day we spend on this gap saves `1` house while spread eats `1` house per day, so over `d = (rem + 1) / 2` days: if `rem` is odd (`rem = 2d - 1`), we save `d` houses (`= (rem + 1) / 2`); if `rem` is even (`rem = 2d`), day `d` has 2 houses left—protecting one saves `d` (`= rem / 2`) while the other infects. Thus `saved += (rem == 1 ? 1 : rem - 1)` was only true up to `rem = 3`, whereas `ll saved_now = max(1LL, rem - 1)`? No: for `rem = 4`, `saved_now = 2`, and `days += (rem == 1 ? 1 : 2)` only holds when `rem <= 3`! For general `rem >= 1`, `ll d = (rem + 1) / 2; saved += max(1LL, rem - d); days += d;`—even cleaner: on day 1 you save 1 and lose 1, and each subsequent day you save 1 and lose 1 until `rem <= 2` (final day saves 1). Specifically: for `rem >= 2`, you spend `days_used = (rem % 2 == 1 ? rem / 2 + 1 : rem / 2)`? Let's keep it exact and simple: each day on the gap saves `1` house, and `1` house is lost to spread on every day except the last if `rem` is odd (`1` protected on final day, `0` lost). Thus `days_spent = (rem + 1) / 2` and `saved_here = (rem + 1) / 2`? Wait: for `rem = 1` -> `1` saved, `1` day. For `rem = 2` -> `1` saved, `1` day. For `rem = 3` -> `2` saved, `2` days. For `rem = 4` -> `2` saved, `2` days. Both `saved` and `days` increase by `(rem + 1) / 2`!
 * * How it runs:
 * Reads `n` and `m`, reads `m` infected indices into `a`, and sorts `a`.
 * Builds `gaps` from interior differences and circular wrap difference, then sorts `gaps` descending.
 * Iterates `g` in `gaps`, computes `rem = g - 2 * days`, breaks if `rem <= 0`, and updates `saved` and `days` with `d = (rem + 1) / 2`.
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
    int n ,m;
    cin >> n >> m;

    vll a(m);
    for(int i =0;i<m;i++){
        cin >> a[i];
    }

    sort(all(a));
    vll gaps;
    for(int i = 0;i<m-1;i++){
        if(a[i+1] - a[i] -1 > 0){
            gaps.pb(a[i+1]-a[i]-1);
        }
    }

    int wrap = (n-a[m-1])+(a[0]-1);
    if(wrap > 0 ){
        gaps.pb(wrap);
    }

    sort(gaps.rbegin(),gaps.rend());

    //we will stop largest gap first
    ll saved =0,days=0;

    for(ll g : gaps){
        ll rem = g - 2*days; // each infected node infects 2 nodes in a single day
        if(rem <=0){
            // all infected
            break;
        }

        if(rem == 1 || rem == 2){
            //we can save only one of it
            saved += 1;
            days += 1;
        }else{
            saved += (rem - 1);//we can save all except 1 
            days += 2;
        }
    }
    cout << n- saved << "\n";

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
