class Solution {
    int dp[1000001][2][3];
private:
    // int solve(vector<int>& prices , int i , bool buy , int limit) { //Only recusion
    //     //Base case
    //     if(i >= prices.size() || limit == 0) {
    //         return 0;
    //     }
    //     int profit = 0;
    //     if(buy) {
    //         int buyProfit = solve(prices , i+1 , 0 , limit) - prices[i];
    //         int skipItProfit = solve(prices , i+1 , 1 , limit) + 0;
    //         profit = max(buyProfit , skipItProfit);
    //     }
    //     else {
    //         int sellItProfit = solve(prices , i+1 , 1 , limit-1) + prices[i];
    //         int skipItProfit = solve(prices , i+1 , 0 , limit);
    //         profit = max(sellItProfit , skipItProfit);
    //     }
    //     return profit;
    // }

    //Using memoization and recursion
    // int solve(vector<int>& prices , int i , bool buy , int limit , vector<vector<vector<int> > > &dp) {
    //     //Base case 
    //     if(i >= prices.size() || limit == 0) {   
    //         return 0; 
    //     }
    //     if(dp[i][buy][limit] != -1) {
    //         return dp[i][buy][limit];
    //     }
    //     int profit = 0;
    //     if(buy) {
    //         int buyProfit = solve(prices , i+1 , 0 , limit , dp) - prices[i];
    //         int skipItProfit = solve(prices , i+1 , 1 , limit , dp) + 0;
    //         profit = max(buyProfit , skipItProfit);
    //     }
    //     else {
    //         int sellItProfit = solve(prices , i+1 , 1 , limit-1 , dp) + prices[i];
    //         int skipItProfit = solve(prices , i+1 , 0 , limit , dp);
    //         profit = max(sellItProfit , skipItProfit);
    //     }
    //     dp[i][buy][limit] = profit;
    //     return profit;
    // }

    //Using Tabulation method
    // int solve(vector<int>& prices) {
    //     int n = prices.size();
    //     vector<vector<vector<int> > > dp(n+1 , vector<vector<int>>(2 , vector<int>(3,0)));
    //     for(int i=n-1 ; i>=0 ; i--) {
    //         for(int buy = 0 ; buy<2 ; buy++) {
    //             for(int limit = 1 ; limit<=2 ; limit++) {
    //                 int profit = 0;
    //                 if(buy) {
    //                     int buyProfit = dp[i+1][0][limit] - prices[i];
    //                     int skipItProfit = dp[i+1][1][limit] + 0;
    //                     profit = max(buyProfit , skipItProfit);
    //                 }
    //                 else {
    //                     int sellItProfit = dp[i+1][1][limit-1] + prices[i];
    //                     int skipItProfit = dp[i+1][0][limit] + 0;
    //                     profit = max(sellItProfit , skipItProfit);
    //                 }
    //                 dp[i][buy][limit] = profit;
    //             }
    //         }
    //     }
    //     return dp[0][1][2];
    // }


    int solve(vector<int>& prices) {
        int n = prices.size();
        vector<vector<vector<int> > > dp(2 , vector<vector<int>>(2 , vector<int>(3,0)));
        for(int i=n-1 ; i>=0 ; i--) {
            for(int buy = 0 ; buy<2 ; buy++) {
                for(int limit = 1 ; limit<=2 ; limit++) {
                    int profit = 0;
                    if(buy) {
                        int buyProfit = dp[1][0][limit] - prices[i];
                        int skipItProfit = dp[1][1][limit] + 0;
                        profit = max(buyProfit , skipItProfit);
                    }
                    else {
                        int sellItProfit = dp[1][1][limit-1] + prices[i];
                        int skipItProfit = dp[1][0][limit] + 0;
                        profit = max(sellItProfit , skipItProfit);
                    }
                    dp[0][buy][limit] = profit;
                }
            }
            dp[1] = dp[0];
        }
        return dp[0][1][2];
    }


    int maximumProfit(vector<int>& prices , int i , int buy , int limit) {
        //Base case
        if(i >= prices.size() || limit == 0) {
            return 0;
        }

        // Cache check
        if(dp[i][buy][limit] != -1) {
            return dp[i][buy][limit];
        }

        // Compute
        int profit = 0;
        if(buy) {
            int buyProfit = maximumProfit(prices , i+1 , 0 , limit) - prices[i];
            int skipProfit = maximumProfit(prices , i+1 , 1 , limit);
            profit = max(buyProfit , skipProfit);
        }
        else{
            int sellProfit = maximumProfit(prices , i+1 , 1 , limit-1) + prices[i];
            int skipProfit = maximumProfit(prices , i+1 , 0 , limit);
            profit = max(sellProfit , skipProfit);
        }


        // Save and return
        return dp[i][buy][limit] = profit;
    }
public:
    int maxProfit(vector<int>& prices) {
        // return solve(prices , 0 , 1 , 2);

        // vector<vector<vector<int> > > dp(prices.size()+1 , vector<vector<int>>(2 , vector<int>(3,-1)));
        // return solve(prices , 0 , 1 , 2 , dp);

        // return solve(prices);

        memset(dp , -1 , sizeof(dp));
        return maximumProfit(prices , 0 , 1 , 2);
    }
};