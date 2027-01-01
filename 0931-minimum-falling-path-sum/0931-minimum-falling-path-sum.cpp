class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& grid) {
        int m=grid.size();
        int n=grid[0].size();
        for(int i=1; i<m; i++){
            for(int j=0; j<n; j++){
                int mne=grid[i-1][j];
                if(j-1>=0){
                    mne=min(mne,grid[i-1][j-1]);
                }
                if(j+1<n){
                    mne=min(mne,grid[i-1][j+1]);
                }
                grid[i][j]+=mne;
            }
        }
        int ans=INT_MAX;
        for(int j=0; j<n; j++) ans=min(ans,grid[m-1][j]);

        return ans;
    }
};


// Recursion + Memoization:
// class Solution {
// public:
//     int m, n;
//     vector<vector<int>> dp;

//     int solve(int i, int j, vector<vector<int>>& grid) {
//         // Out of bounds
//         if (j < 0 || j >= n) return 1e9;
        
//         // Base case: reached the first row
//         if (i == 0) return grid[0][j];
        
//         if (dp[i][j] != INT_MAX) return dp[i][j];
        
//         int up = solve(i - 1, j, grid);
//         int ld = solve(i - 1, j - 1, grid);
//         int rd = solve(i - 1, j + 1, grid);
        
//         return dp[i][j] = grid[i][j] + min({up, ld, rd});
//     }

//     int minFallingPathSum(vector<vector<int>>& grid) {
//         m = grid.size();
//         n = grid[0].size();
//         dp.assign(m, vector<int>(n, INT_MAX));
        
//         int ans = INT_MAX;
//         for (int j = 0; j < n; j++) {
//             ans = min(ans, solve(m - 1, j, grid));
//         }
        
//         return ans;
//     }
// };