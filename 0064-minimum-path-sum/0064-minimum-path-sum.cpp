// Bottom  Up :
class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        for(int i=1; i<m; i++){
            grid[i][0] += grid[i-1][0];
        }
        for(int j=1; j<n; j++){
            grid[0][j] += grid[0][j-1];
        }

        for(int i=1; i<m; i++){
            for(int j=1; j<n; j++){
                grid[i][j] += min(grid[i-1][j],grid[i][j-1]);
            }
        }
        return grid[m-1][n-1];
    }
};


// Recursion + Memoisation :
// class Solution {
// public:
//     int m, n;
    
//     int solve(int i, int j, vector<vector<int>>& grid, vector<vector<int>>& dp) {
//         // 1. Base case for the starting cell
//         if (i == 0 && j == 0) return grid[0][0];
        
//         // 2. Out-of-bounds paths should never be chosen
//         if (i < 0 || j < 0) return INT_MAX;
        
//         // 3. Return cached result if already computed
//         if (dp[i][j] != -1) return dp[i][j];
        
//         int left = solve(i, j - 1, grid, dp);
//         int up = solve(i - 1, j, grid, dp);
        
//         return dp[i][j] = grid[i][j] + min(left, up);
//     }
    
//     int minPathSum(vector<vector<int>>& grid) {
//         m = grid.size();
//         n = grid[0].size();
//         vector<vector<int>> dp(m, vector<int>(n, -1));
//         return solve(m - 1, n - 1, grid, dp);
//     }
// };
