class Solution {
int dp[301][301];
int solve(vector<vector<int>>& matrix , int i , int j) {
    //Pruning
    if(i<0 || j<0) {
        return 0;
    }

    // Base case
    if(i >= matrix.size() || j >= matrix[0].size()) {
        return 0;
    }

    if(matrix[i][j] == 0) {
        return 0;
    }

    // Cache check
    if(dp[i][j] != -1) {
        return dp[i][j];
    }


    // Compute
    int right = solve(matrix , i , j+1);
    int down = solve(matrix , i+1 , j);
    int diagonal = solve(matrix , i+1 , j+1);
    int curr = 1 + min(diagonal , min(right , down));
    
    // Save and return
    return dp[i][j] = curr;
}

public:
    int countSquares(vector<vector<int>>& matrix) {
        memset(dp , -1 , sizeof(dp));
        int ans = 0;
        for(int i=0 ; i<matrix.size() ; i++) {
            for(int j=0 ; j<matrix[0].size() ; j++) {
                ans += solve(matrix , i , j);
            }
        }
        return ans;
    }
};