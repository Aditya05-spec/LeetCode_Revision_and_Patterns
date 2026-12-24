class Solution {
private:
    int dp[51][51][51][51];
    int solve(int r1 , int c1 , int r2 , int c2 , vector<vector<int>>& grid) {
        //Pruning
        if(r1 >= grid.size() || c1 >= grid[0].size() || r2 >= grid.size() || c2 >= grid[0].size() || grid[r1][c1] == -1 || grid[r2][c2] == -1) {
            return INT_MIN;
        }

        //Base case
        if(r1 == grid.size()-1 && c1 == grid[0].size()-1) {
            return grid[r1][c1];
        }

        // Cache check
        if(dp[r1][c1][r2][c2] != -1) {
            return dp[r1][c1][r2][c2];
        }

        int q1 = grid[r1][c1];
        int q2 = grid[r2][c2];
        int cherries = 0;
        // Compute
        if(r1 == r2 && c1 == c2) {
            cherries += grid[r1][c1];
        }
        else {
            cherries += q1+q2;
        }

        int op1 = solve(r1+1 , c1 , r2+1 , c2 , grid);
        int op2 = solve(r1+1 , c1 , r2 , c2+1 , grid);
        int op3 = solve(r1 , c1+1 , r2+1 , c2 , grid);
        int op4 = solve(r1 , c1+1 , r2 , c2+1 , grid);

        // save and return
        int best = max(max(op1 , op2) , max(op3 , op4));
        if(best == INT_MIN) {
            return dp[r1][c1][r2][c2] = INT_MIN;
        }

        return dp[r1][c1][r2][c2] = best + cherries;
    }

public:
    int cherryPickup(vector<vector<int>>& grid) {
        memset(dp , -1 , sizeof(dp));

        int ans = solve(0,0,0,0,grid);
        if(ans < 0) {
            return 0;
        }
        return ans;
    }
};