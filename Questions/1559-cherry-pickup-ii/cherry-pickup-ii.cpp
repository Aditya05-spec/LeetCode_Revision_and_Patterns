class Solution {
int dp[71][71][71];

private:
    int solve(vector<vector<int>>& grid , int r1 , int c1 , int c2) {
        //Pruning
        if(r1 > grid.size() || c1 >= grid[0].size() || c1 < 0 || c2 >= grid[0].size() || c2 < 0) {
            return 0;
        }


        //Base case
        if(r1 == grid.size()-1) {
            if(c1 == c2) {
                return grid[r1][c1];
            }

            return grid[r1][c1] + grid[r1][c2];
        }

        // Cache check
        if(dp[r1][c1][c2] != -1) {
            return dp[r1][c1][c2];
        }

        // Compute
        int cherries = 0;
        int q1 = grid[r1][c1];
        int q2 = grid[r1][c2];
        if(c1 == c2) {
            cherries += q1;
        }
        else {
            cherries += q1+q2;
        }

        int ans = 0;
        for(int i = -1 ; i<=1 ; i++) {
            for(int j=-1 ; j<=1 ; j++) {
                int maxi = solve(grid , r1+1 , c1+i , c2+j);
                ans = max(ans , maxi);
            }
        }

        // Save and return
        return dp[r1][c1][c2] = ans + cherries;
    }

public:
    int cherryPickup(vector<vector<int>>& grid) {
        memset(dp , -1 , sizeof(dp));
        return solve(grid , 0 , 0 , grid[0].size()-1);
    }
};