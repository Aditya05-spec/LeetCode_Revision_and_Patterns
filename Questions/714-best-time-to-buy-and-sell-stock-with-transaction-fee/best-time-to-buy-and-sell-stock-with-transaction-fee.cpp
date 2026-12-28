class Solution {
    int dp[100001][2];
private:
    int maxProfitRE(vector<int>& prices, int &fee , int i , bool buy , vector<vector<int> > &dp) {
        //Base case
        if(i >= prices.size()) {
            return 0;
        }

        if(dp[i][buy] != -1) {
            return dp[i][buy];
        }

        int profit = 0;
        if(buy) {
            int buyProfit = maxProfitRE(prices , fee , i+1 , 0 , dp) - prices[i];
            int skipProfit = maxProfitRE(prices , fee , i+1 , 1 , dp);
            profit = max(buyProfit , skipProfit);
        }
        else {
            int sellProfit = maxProfitRE(prices , fee , i+1 , 1 , dp) + prices[i] - fee;
            int skipProfit = maxProfitRE(prices , fee , i+1 , 0 , dp);
            profit = max(sellProfit , skipProfit);
        }
        dp[i][buy] = profit;
        return dp[i][buy];
    }

    int maximumProfit(vector<int>& prices , int i , int buy , int &fees) {
        //Base case
        if(i >= prices.size()) {
            return 0;
        }

        // Cache check
        if(dp[i][buy] != -1) {
            return dp[i][buy];
        }

        // Compute
        int profit = 0;
        if(buy) {
            int buyProfit = maximumProfit(prices , i+1 , 0 , fees) - prices[i];
            int skipProfit = maximumProfit(prices , i+1 , 1 , fees);
            profit = max(buyProfit , skipProfit);
        }
        else{
            int sellProfit = maximumProfit(prices , i+1 , 1 , fees) + prices[i] - fees;
            int skipProfit = maximumProfit(prices , i+1 , 0 , fees);
            profit = max(sellProfit , skipProfit);
        }


        // Save and return
        return dp[i][buy] = profit;
    }

public:
    int maxProfit(vector<int>& prices, int fee) {
        // vector<vector<int> > dp(prices.size()+1 , vector<int>(2 , -1));
        // return maxProfitRE(prices , fee , 0 , 1 , dp);

        memset(dp , -1 , sizeof(dp));
        return maximumProfit(prices , 0 , 1 , fee);
    }
};