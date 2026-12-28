class Solution {
private:
    int dp[100001][3];
    // int solve(vector<int>& prices , int i , int buy) { //only recursion
    //     //Base case
    //     if(i >= prices.size()) {
    //         return 0;
    //     }

    //     int profit = 0;
    //     if(buy) {
    //         int buyItProfit = solve(prices , i+1 , 0) - prices[i];
    //         int skipItProfit = solve(prices , i+1 , 1) + 0;
    //         profit = max(buyItProfit , skipItProfit);
    //     }   
    //     else {
    //         int sellItProfit = solve(prices , i+1 , 1) + prices[i];
    //         int skipItProfit = 0 + solve(prices , i+1 , 0);
    //         profit = max(sellItProfit , skipItProfit);
    //     }
    //     return profit;
    // }

    int solve(vector<int>& prices , int i , int buy , vector<vector<int> > &dp) { //Usinf memoization and recursion
        //Base case
        if(i >= prices.size()) {
            return 0;
        }

        if(dp[i][buy] != -1) {
            return dp[i][buy];
        }

        int profit = 0;
        if(buy) {
            int buyItProfit = solve(prices , i+1 , 0 , dp) - prices[i];
            int skipItProfit = solve(prices , i+1 , 1 , dp) + 0;
            profit = max(buyItProfit , skipItProfit);
        }   
        else {
            int sellItProfit = solve(prices , i+1 , 1 , dp) + prices[i];
            int skipItProfit = 0 + solve(prices , i+1 , 0 , dp);
            profit = max(sellItProfit , skipItProfit);
        }
        dp[i][buy] = profit;
        return dp[i][buy];
    }


    int maximumProfit(vector<int>& prices , int i , int buy) {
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
            int buyProfit = maximumProfit(prices , i+1 , 0) - prices[i];
            int skipProfit = maximumProfit(prices , i+1 , 1);
            profit = max(buyProfit , skipProfit);
        }
        else {
            int sellProfit = maximumProfit(prices , i+1 , 1) + prices[i];
            int skipProfit = maximumProfit(prices , i+1 , 0);
            profit = max(sellProfit , skipProfit);
        }

        // Return ans save
        return dp[i][buy] = profit;
    }

public:
    int maxProfit(vector<int>& prices) {
        // return solve(prices , 0 , true);
        memset(dp , -1 , sizeof(dp));

        // vector<vector<int> >dp(prices.size()+1 , vector<int>(2,-1));
        // return solve(prices , 0 , true , dp);
        return maximumProfit(prices , 0 , true);
    }
};