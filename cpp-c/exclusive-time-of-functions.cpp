/*Leetcode ps -  Exclusive Time of Functions
On a single-threaded CPU, we execute a program containing n functions. Each function has a unique ID between 0 and n - 1.
Function calls are stored in a call stack: when a function call starts, its ID is pushed onto the stack, and when a function call ends, its ID is popped off the stack. The function whose ID is at the top of the stack is the current function being executed. Each time a function starts or ends, we write a log with the ID, whether it started or ended, and the timestamp.
You are given a list logs, where logs[i] represents the ith log message formatted as a string "{function_id}:{"start" | "end"}:{timestamp}". For example, "0:start:3" means a function call with function ID 0 started at the beginning of timestamp 3, and "1:end:2" means a function call with function ID 1 ended at the end of timestamp 2. Note that a function can be called multiple times, possibly recursively.
A function's exclusive time is the sum of execution times for all function calls in the program. For example, if a function is called twice, one call executing for 2 time units and another call executing for 1 time unit, the exclusive time is 2 + 1 = 3.
Return the exclusive time of each function in an array, where the value at the ith index represents the exclusive time for the function with ID i*/



/* Approach - Call-Stack Interval Accounting with Next-Unassigned Timestamp / Exclusive Time of Functions (Time: O(L), Space: O(N + L))
 * Parses each `"fid:action:time"` log entry, tracks the active call stack `stk`, and attributes elapsed half-open/closed time slices to `res[stk.top()]` using `prev` as the start of the next unassigned timestamp.
 * * Observation:
 * - The core invariant is Timestamp Boundary Continuity (LeetCode 636 - Exclusive Time of Functions): timestamps are inclusive discrete units, so `prev` always stores the first uncharged tick. On `start` at `time`, the currently running function (`stk.top()`) owns `[prev, time - 1]`, contributing `time - prev`, and `prev` advances to `time`. On `end` at `time`, the finishing function owns `[prev, time]`, contributing `time - prev + 1`, and `prev` advances to `time + 1` so the next event starts cleanly after `time`.
 * - (Parser Overhead & Safety): `spl` allocates temporary `string` substrings and a `vector<int>` on every log line; using a lightweight `struct Log { int fid, type, time; };` and `string_view` avoids heap churn. Also ensure `logs` is non-empty before assuming `stk` is non-empty on `end`.
 * - (Optimal Complexity): Each log is parsed and pushed/popped once in O(L) time (where `L = logs.size()`), with O(N + L) space for `res` and the call stack.
 * * How it runs:
 * For each log, parses `(fid, action, time)` via `spl`.
 * On `start` (`0`), credits `time - prev` to `stk.top()` if non-empty, sets `prev = time`, and pushes `fid`.
 * On `end` (`1`), credits `time - prev + 1` to `stk.top()`, pops `stk`, and sets `prev = time + 1`.
 */



class Solution {
public:
    vector<int> spl(const string& l) {
        size_t p1 = l.find(':');
        size_t p2 = l.find(':', p1 + 1);

        int fid = stoi(l.substr(0, p1));
        string action = l.substr(p1 + 1, p2 - p1 - 1);
        int time = stoi(l.substr(p2 + 1));

        int type = (action == "start") ? 0 : 1;
        return {fid, type, time};
    }

    vector<int> exclusiveTime(int n, vector<string>& logs) {
        int prev = 0; // beginning of the next unassigned time unit
        stack<int> stk;
        vector<int> res(n, 0);

        for (const string& l : logs) {
            vector<int> lg = spl(l);
            int fid = lg[0];
            int action = lg[1];
            int time = lg[2];

            if (action == 0) { // start
                if (!stk.empty()) {
                    res[stk.top()] += time - prev;
                }
                prev = time;
                stk.push(fid);
            } else { // end
                res[stk.top()] += time - prev + 1;
                stk.pop();
                prev = time + 1;
            }
        }
        return res;
    }
};
