class Solution {
    int dp[50001][2];
private:
    int maximumProfit(vector<int>& prices , int i , int buy) {
        //Base case
        if(i >= prices.size()) {
            return 0;
        }

        // cache check
        if(dp[i][buy] != -1) {
            return dp[i][buy];
        }

        // Compute
        int profit = 0;
        if(buy) {
            int buyProfit = maximumProfit(prices , i+1 , 0) - prices[i];
            int skipProfit = maximumProfit(prices , i+1 , 1);
            profit = max(buyProfit , skipProfit);
        }
        else{
            int sellProfit = maximumProfit(prices , i+2 , 1) + prices[i];
            int skipProfit = maximumProfit(prices , i+1 , 0);
            profit = max(sellProfit , skipProfit);
        }

        // Save and return
        return dp[i][buy] = profit;
    }

public:
    int maxProfit(vector<int>& prices) {
        memset(dp , -1 , sizeof(dp));
        return maximumProfit(prices , 0 , 1);
    }
};