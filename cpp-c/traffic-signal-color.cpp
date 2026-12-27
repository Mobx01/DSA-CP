/*Leetcode ps -3894. Traffic Signal Color
You are given an integer timer representing the remaining time (in seconds) on a traffic signal.
The signal follows these rules:
If timer == 0, the signal is "Green"
If timer == 30, the signal is "Orange"
If 30 < timer <= 90, the signal is "Red"
Return the current state of the signal. If none of the above conditions are met, return "Invalid".*/



/* Approach - Direct Conditional Threshold Dispatch / Traffic Signal (Time: O(1), Space: O(1))
 * Evaluates exact and range guards on `timer` in order (`0` -> `"Green"`, `30` -> `"Orange"`, `(30, 90]` -> `"Red"`, otherwise `"Invalid"`).
 * * Observation:
 * - The core invariant is Disjoint Guard Ordering: each branch maps a specific signal state (`timer == 0`, `timer == 30`, and `30 < timer <= 90`) without overlap, and any remaining value falls through to `"Invalid"`.
 * - (Spec Verification Note): Double-check the exact problem statement for boundary values—in particular whether `timer` strictly between `0` and `30` (or `> 90`) should return `"Invalid"`, and whether `Orange` is only at `30` rather than a range.
 * - (Optimal Complexity): A fixed chain of comparisons executes in O(1) time and O(1) space.
 * * How it runs:
 * Checks `timer == 0`, then `timer == 30`, then `timer > 30 && timer <= 90`, returning the matching color string or `"Invalid"` otherwise.
 */



class Solution {
public:
    string trafficSignal(int timer) {
        if(timer == 0)return "Green";
        if(timer == 30)return "Orange";
        if(timer > 30 && timer <= 90)return "Red";
        return "Invalid";
    }
};
