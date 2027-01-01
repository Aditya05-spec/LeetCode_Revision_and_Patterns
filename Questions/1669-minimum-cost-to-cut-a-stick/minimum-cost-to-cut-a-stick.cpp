class Solution {
    vector<int> newCuts;
    int dp[103][103];
private:
    int solve(vector<int>& cuts , int left , int right) {
        //Pruning


        // Base case
        if(right-left == 1) {
            return 0;
        }

        // Cache check
        if(dp[left][right] != -1) {
            return dp[left][right];
        }

        // Compute
        int ans = 1e9;
        for(int i=left+1 ; i<right ; i++) {
            int cost = cuts[right] - cuts[left] + solve(cuts , left , i) + solve(cuts , i ,right);
            ans = min(ans , cost);
        }


        // Save and return
        return dp[left][right] = ans;
    }

public:
    int minCost(int n, vector<int>& cuts) {
        newCuts.push_back(0);

        for (int x : cuts) {
            newCuts.push_back(x);
        }

        newCuts.push_back(n);
        sort(newCuts.begin() , newCuts.end());
        memset(dp , -1 , sizeof(dp));
        
        return solve(newCuts , 0 , newCuts.size()-1);
    }
};