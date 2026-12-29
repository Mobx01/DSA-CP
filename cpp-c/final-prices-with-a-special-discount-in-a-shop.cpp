/*Leetcode ps - Final Prices With a Special Discount in a Shop
You are given an integer array prices where prices[i] is the price of the ith item in a shop.
There is a special discount for items in the shop. If you buy the ith item, then you will receive a discount equivalent to prices[j] where j is the minimum index such that j > i and prices[j] <= prices[i]. Otherwise, you will not receive any discount at all.
Return an integer array answer where answer[i] is the final price you will pay for the ith item of the shop, considering the special discount.*/




/* Approach - Right-to-Left Monotonic Value Stack for Next Smaller or Equal Discount / Final Prices With a Special Discount in a Shop (Time: O(N), Space: O(N))
 * Computes each item's discount via a reverse monotonic stack of prices (`nextSmallerOrEqualEle`), popping strictly greater values so the top holds the nearest rightward element `<= arr[i]`, then subtracts `dis[i]` from `prices[i]`.
 * * Observation:
 * - The core invariant is Backward Monotonic Suffix (LeetCode 1475): scanning `i` from `n - 1` down to `0` keeps `st` strictly increasing from top to bottom among candidates to the right of `i`. Popping only `st.top() > arr[i]` preserves duplicate/equal values as valid discounts, and leaving `result[i] = 0` when `st` is empty gives zero discount when no valid item follows.
 * - (Value Stack vs. Index Stack): Storing values directly avoids an extra array lookup and matches the requested discount value immediately; note that if you ever need the *index* of the discounting item (not just its value), you must store indices instead.
 * - (Optimal Complexity): Each element is pushed once and popped at most once in `nextSmallerOrEqualEle`, giving O(N) time and O(N) auxiliary space (plus O(N) for `dis` and `fin`).
 * * How it runs:
 * Loops `i` from `n - 1` down to `0`, discarding `st.top() > arr[i]`, recording `st.top()` as `dis[i]` if non-empty, and pushing `arr[i]`.
 * Builds `fin[i] = prices[i] - dis[i]` across `0..n - 1` and returns `fin`.
 */




class Solution {
public:
    vector<int> nextSmallerOrEqualEle(vector<int>& arr) {
        int n = arr.size();
        //discount is 0 when no valid element exists to the right
        vector<int> result(n, 0);
        stack<int> st;

        for (int i = n - 1; i >= 0; i--) {
            //pop only strictly greater elements so equal values remain valid discounts
            while (!st.empty() && st.top() > arr[i]) {
                st.pop();
            }
            if (!st.empty()) {
                result[i] = st.top();
            }
            st.push(arr[i]);
        }
        return result;
    }

    vector<int> finalPrices(vector<int>& prices) {
        vector<int> dis = nextSmallerOrEqualEle(prices);
        int n = prices.size();
        vector<int> fin(n);
        for (int i = 0; i < n; i++) {
            fin[i] = prices[i] - dis[i];
        }
        return fin;
    }
};
