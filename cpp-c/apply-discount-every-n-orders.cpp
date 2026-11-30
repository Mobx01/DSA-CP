/*Leetcode ps-1357. Apply Discount Every n Orders
There is a supermarket that is frequented by many customers. The products sold at the supermarket are represented as two parallel integer arrays products and prices, where the ith product has an ID of products[i] and a price of prices[i].
When a customer is paying, their bill is represented as two parallel integer arrays product and amount, where the jth product they purchased has an ID of product[j], and amount[j] is how much of the product they bought. Their subtotal is calculated as the sum of each amount[j] * (price of the jth product).
The supermarket decided to have a sale. Every nth customer paying for their groceries will be given a percentage discount. The discount amount is given by discount, where they will be given discount percent off their subtotal. More formally, if their subtotal is bill, then they would actually pay bill * ((100 - discount) / 100).
Implement the Cashier class:
Cashier(int n, int discount, int[] products, int[] prices) Initializes the object with n, the discount, and the products and their prices.
double getBill(int[] product, int[] amount) Returns the final total of the bill with the discount applied (if any). Answers within 10-5 of the actual value will be accepted.*/




/* Approach - Hash-Mapped Product Lookup with Periodic Customer Counter / Apply Discount Every n Orders (Time: O(P + K) init, O(M) per getBill, Space: O(P))
 * Maps product IDs to prices in an `unordered_map` for $O(1)$ lookups and tracks customer visits with counter `i` to apply the discount on every `nth` bill.
 * * Observation: 
 * - The core invariant is periodic discount cadence (`i % nth == 0`) paired with direct price lookup (`prc[product[j]]`). Let `P` be the number of distinct products, `M` be items in a single bill, and `K` be total `getBill` calls.
 * - (Type & Parameter Hygiene): In `getBill`, `sz` is typed as `double` instead of `int` or `size_t`—use `size_t sz = product.size()` for loop bounds. Also pass `const vector<int>& product, const vector<int>& amount` by const reference to avoid copying vectors on every call.
 * - (Optimal Complexity): Constructor takes O(P) time and O(P) space; each `getBill` takes O(M) time and O(1) extra space, or O(P + sum(M_q)) across `K` queries.
 * * How it runs:
 * First, the constructor stores each `products[j] -> prices[j]` pair in `prc` and initializes customer counter `i = 0`, interval `nth`, and `dis`.
 * Each `getBill` increments `i`, sums `amount[j] * prc[product[j]]` across items, and multiplies by `(100.0 - dis) / 100.0` when `i % nth == 0`.
 */



class Cashier {
public:
    int i,nth,dis;
    unordered_map<int,int> prc;
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        int sz = prices.size();
        for(int j =0;j<sz;j++){
            prc[products[j]] = prices[j];
        }
        i=0;
        nth = n;
        dis = discount;
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        i++;
        double total = 0,sz=product.size();
        for(int j =0;j<sz;j++){
            total += amount[j]*prc[product[j]];
        }
        if(i%nth == 0){
            //apply discount
            total = total*(100.0-dis)/100.0;
        }
        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
