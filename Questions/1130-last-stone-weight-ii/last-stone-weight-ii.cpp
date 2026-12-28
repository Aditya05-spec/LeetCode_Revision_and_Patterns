class Solution {
    int dp[31][100001];
private:
    int solve(vector<int>& stones , int i , int combo , int &total) {
        //Pruning


        // Base case
        if(i == stones.size()-1) {
            int combo2 = total - combo;
            return abs(combo-combo2);
        }

        // Cache check
        if(dp[i][combo] != -1) {
            return dp[i][combo];
        }

        // Compute
        int include = solve(stones , i+1 , combo + stones[i] , total);
        int exclude = solve(stones , i+1 , combo , total);

        // Save and return
        return dp[i][combo] = min(include , exclude);
    }

public:
    int lastStoneWeightII(vector<int>& stones) {
        int total = accumulate(stones.begin() , stones.end(), 0);
        memset(dp , -1 , sizeof(dp));
        return solve(stones , 0 , 0 , total);
    }
};