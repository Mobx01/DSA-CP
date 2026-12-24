/*319. Bulb Switcher
There are n bulbs that are initially off. You first turn on all the bulbs, then you turn off every second bulb
On the third round, you toggle every third bulb (turning on if it's off or turning off if it's on). For the ith round, you toggle every i bulb. For the nth round, you only toggle the last bulb.
Return the number of bulbs that are on after n rounds.*/



/* Approach - Perfect-Square Divisor Parity Count / Bulb Switcher (Time: O(1), Space: O(1))
 * Returns `floor(sqrt(n))` directly because a bulb at 1-based position `k` ends up ON after `n` rounds iff it is toggled an odd number of times, which holds iff `k` is a perfect square.
 * * Observation:
 * - The core invariant is Divisor-Count Parity & Perfect Squares (LeetCode 319 - Bulb Switcher): round `i` toggles every bulb whose index `k` is divisible by `i`, so bulb `k` is toggled once for each positive divisor of `k`. Non-square integers have divisors in distinct `(d, k / d)` pairs (even count -> OFF), whereas perfect squares have an unpaired `sqrt(k)` divisor (odd count -> ON). The count of perfect squares in `[1, n]` is `floor(sqrt(n))`.
 * - (Floating-Point Precision Note): `std::sqrt(double)` is exact for all 32-bit `int` inputs in practice, though `static_cast<int>(sqrt(static_cast<double>(n)))` makes the narrowing conversion explicit—and for `n <= 0`, guarding `if (n <= 0) return 0;` prevents negative-input UB.
 * - (Optimal Complexity): Single hardware/libm square-root evaluation gives O(1) time and O(1) space.
 * * How it runs:
 * Computes `sqrt(n)` and implicitly converts the floating-point result to `int` (truncating toward zero), returning the number of perfect squares `<= n`.
 */


class Solution {
public:
    int bulbSwitch(int n) {
        return sqrt(n);
    }
};
