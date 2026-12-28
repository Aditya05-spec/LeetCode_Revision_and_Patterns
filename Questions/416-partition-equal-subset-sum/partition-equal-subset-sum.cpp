class Solution {
    int dp[201][100001];
private:
    //     bool canWeDoPartitionOrNOt(vector<int>& nums , int index , int target) { // Only by Recursion
    //     //Base case
    //     if(index == 0) {
    //         return nums[0] == target;
    //     }

    //     if(target == 0) {
    //         return true;
    //     }

    //     if(target < 0) {
    //         return false;
    //     }

    //     bool include = false;
    //     if(nums[index] <= target) {
    //         include = canWeDoPartitionOrNOt(nums , index-1 , target-nums[index]);
    //     }

    //     bool exclude = canWeDoPartitionOrNOt(nums , index-1 , target);

    //     bool ans = include || exclude;

    //     return ans;
    // }

    //     bool canWeDoPartitionOrNOt(vector<int>& nums , int index , int target , vector<vector<int> > &dp) { //Recrsion with memoization
    //     //Base case
    //     if(index == 0) {
    //         return nums[0] == target;
    //     }

    //     if(target == 0) {
    //         return true;
    //     }

    //     if(target < 0) {
    //         return false;
    //     }

    //     if(dp[index][target] != -1) {
    //         return dp[index][target];
    //     }

    //     bool include = false;
    //     if(nums[index] <= target) {
    //         include = canWeDoPartitionOrNOt(nums , index-1 , target-nums[index] , dp);
    //     }

    //     bool exclude = canWeDoPartitionOrNOt(nums , index-1 , target , dp);

    //     bool ans = include || exclude;
    //     dp[index][target] = ans;

    //     return dp[index][target];
    // }

    // bool canWeDoPartitionOrNOt(vector<int>& nums , int n , int target) { //Using BottomUp approach or Tabulation method
    //     vector<vector<bool> > dp(n , vector<bool>(target+1 , false));
    //     dp[0][0] = true;
    //     if(nums[0] <= target) {
    //         dp[0][nums[0]] = true;
    //     }

    //     for(int index = 1 ; index<n ; index++) {
    //         for(int val = 0 ; val<=target ; val++) {
    //             bool include = false;
    //             if(nums[index] <= val) {
    //                 include = dp[index-1][val-nums[index]];
    //             }

    //             bool exclude = dp[index-1][val];

    //             bool ans = include || exclude;
    //             dp[index][val] = ans;
    //         }
    //     }
    //     return dp[n-1][target];
    // }

    bool canWeDoPartitionOrNOt(vector<int>& nums , int target) { //Using 1D dp
        vector<bool> dp(target+1 , false); 

        dp[0] = true;
        for(auto num : nums) {
            for(int val=target ; val>=0 ; val--) {
                bool include = false;
                if(num <= val) {
                    include = dp[val-num];
                }

                bool exclude = dp[val];

                bool ans = include || exclude;
                dp[val] = ans;
            }
        }
        return dp[target];
    } 

    bool canWePartition(vector<int>& nums , int i , int target) {
        //Pruning
        if(target < 0) {
            return 0;
        }

        // Base case
        if(target == 0) {
            return 1;
        }

        if(i == nums.size()-1) {
            return nums[nums.size()-1] == target;
        }

        // Cache check
        if(dp[i][target] != -1) {
            return dp[i][target];
        }

        // Compute
        int include = 0;
        if(nums[i] <= target) {
            include = canWePartition(nums , i+1 , target-nums[i]);
        }

        int exclude = canWePartition(nums , i+1 , target);

        // Save and return
        return dp[i][target] = include || exclude;
    }

public:
    bool canPartition(vector<int>& nums) {
        int target = 0;
        for(auto i : nums) {
            target += i;
        }

        if(target % 2 != 0) {
            return false;
        }

        int index = nums.size();
        // vector<vector<int> > dp(index , vector<int>(target+1 , -1));
        // bool ans = canWeDoPartitionOrNOt(nums , index-1 , target/2 , dp);

        // bool ans = canWeDoPartitionOrNOt(nums , target/2);
        // return ans;

        memset(dp , -1 , sizeof(dp));
        return canWePartition(nums , 0 , target/2);
    }
};