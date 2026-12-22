
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {

        int n = prices.size();

        if (k >= n / 2) {
            int profit = 0;

            for (int i = 1; i < n; i++) {
                if (prices[i] > prices[i - 1]) {
                    profit += prices[i] - prices[i - 1];
                }
            }

            return profit;
        }

        vector<int> buy(k + 1, INT_MIN);
        vector<int> sell(k + 1, 0);

        for (int price : prices) {
            for (int t = 1; t <= k; t++) {

                buy[t] = max(
                    buy[t],
                    sell[t - 1] - price
                );

                sell[t] = max(
                    sell[t],
                    buy[t] + price
                );
            }
        }

        return sell[k];
    }
};

int main() {

    Solution solution;

    int k = 2;
    vector<int> prices = {3, 2, 6, 5, 0, 3};

    int result = solution.maxProfit(k, prices);

    cout << "Maximum Profit: " << result << endl;

    return 0;
}
