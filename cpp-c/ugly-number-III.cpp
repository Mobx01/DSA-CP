/*Leetcode ps-1201. Ugly Number III
An ugly number is a positive integer that is divisible by a, b, or c.
Given four integers n, a, b, and c, return the nth ugly number.*/




/* Approach - Binary Search on Answer with Inclusion-Exclusion Counting / Ugly Number III (Time: O(log(MAX_VAL) + log(max(a,b,c))), Space: O(1))
 * Combines monotonic binary search over candidate values `[lo, hg]` with the inclusion-exclusion principle to count multiples of `a`, `b`, or `c` up to `m` in $O(1)$ arithmetic steps.
 * * Observation: 
 * - The core invariant is monotonicity of `count(m)` (LeetCode 1201 - Ugly Number III): as `m` increases, the number of positive integers `<= m` divisible by at least one of `a`, `b`, or `c` never decreases. By inclusion-exclusion, `count(m) = |A| + |B| + |C| - |A ∩ B| - |A ∩ C| - |B ∩ C| + |A ∩ B ∩ C|`, where each intersection size up to `m` is `m / lcm(...)`.
 * - (Overflow-Safe LCM & Search Bound): Computing LCM via `(x / gcd(x, y)) * y` avoids multiplying raw values first, and using `long long` prevents overflow during `count(m)` and binary search midpoints. Note that for large `n` and large `a, b, c` (up to `2 * 10^9`), raising `hg` or using `min(2000000000LL, n * min({la, lb, lc}))`—or `4e18` / `LLONG_MAX` if constraints allow—guards against tight upper bounds while keeping binary search to ~61 iterations at most.
 * - (Optimal Complexity): Computing LCMs takes $O(\log(\max(a, b, c)))$ time via Euclidean GCD, and binary search runs $O(\log(\text{range}))$ iterations of $O(1)$ work with $O(1)$ space.
 * * How it runs:
 * Precomputes pairwise and triple LCMs (`ab`, `ac`, `bc`, `abc`) in `long long`.
 * Binary searches `m` in `[lo, hg]`: if `count(m) >= n`, shrinks `hg = m`; otherwise sets `lo = m + 1`.
 * Returns the smallest `m` where `count(m) >= n`.
 */




class Solution {
public:
    long long count(long long m, long long a, long long b, long long c, 
                    long long ab, long long ac, long long bc, long long abc) {
        return m/a + m/b + m/c - m/ab - m/ac - m/bc + m/abc;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        
        long long ab = (la / gcd(la, lb)) * lb;
        long long ac = (la / gcd(la, lc)) * lc;
        long long bc = (lb / gcd(lb, lc)) * lc;
        long long abc = (ab / gcd(ab, lc)) * lc;

        long long lo = 1, hg = 2000000000LL;

        while (lo < hg) {
            long long m = lo + (hg - lo) / 2;
            if (count(m, la, lb, lc, ab, ac, bc, abc) >= n) {
                hg = m;
            } else {
                lo = m + 1;
            }
        }
        return static_cast<int>(lo);
    }
};
