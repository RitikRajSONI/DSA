class Solution {
public:
    typedef long long LL;
    int MOD = 1e9 + 7;
    
    int maxProductPath(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<pair<LL, LL>>> dp(m, vector<pair<LL, LL>>(n));
        
        dp[0][0] = {grid[0][0], grid[0][0]};
        
        // First column
        for (int i = 1; i < m; i++) {
            LL val = dp[i - 1][0].first * grid[i][0];
            dp[i][0] = {val, val};
        }
        
        // First row (fixed bound to n and index to grid[0][j])
        for (int j = 1; j < n; j++) {
            LL val = dp[0][j - 1].first * grid[0][j];
            dp[0][j] = {val, val};
        }
        
        // Rest of the grid
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                auto [mxd, mnd] = dp[i - 1][j];
                auto [mxr, mnr] = dp[i][j - 1];
                LL curr = grid[i][j];

                LL mxv = max({curr * mxd, curr * mnd, curr * mxr, curr * mnr});
                LL mnv = min({curr * mxd, curr * mnd, curr * mxr, curr * mnr});
                dp[i][j] = {mxv, mnv};
            }
        }
        
        LL ans = dp[m - 1][n - 1].first;
        return ans >= 0 ? ans % MOD : -1;
    }
};

// class Solution {
// public:
//     typedef long long LL;
//     int m,n;
//     int MOD = 1e9+7;
//     vector<vector<pair<LL,LL>>> dp;
//     pair<LL,LL> solve(int i, int j,vector<vector<int>>& grid){
//         if(i==m-1 && j==n-1) return {grid[i][j],grid[i][j]};
        
//         if (dp[i][j] != make_pair(LLONG_MIN, LLONG_MAX)) return dp[i][j];

//         LL minVal=LLONG_MAX,maxVal=LLONG_MIN;
//         if(i+1<m){
//             auto [dl,dr] = solve(i+1,j,grid);
//             maxVal = max({maxVal,grid[i][j]*dl,grid[i][j]*dr});
//             minVal = min({minVal,grid[i][j]*dl,grid[i][j]*dr});
//         }
//         if(j+1<n){
//             auto [rl,rr] = solve(i,j+1,grid);
//             maxVal = max({maxVal,grid[i][j]*rl,grid[i][j]*rr});
//             minVal = min({minVal,grid[i][j]*rl,grid[i][j]*rr});
//         }

//         return dp[i][j] = {maxVal,minVal}; 
//     }
//     int maxProductPath(vector<vector<int>>& grid) {
//         m = grid.size();
//         n = grid[0].size();
//         dp.assign(m, vector<pair<LL, LL>>(n,{LLONG_MIN,LLONG_MAX}));
//         LL ans= solve(0,0,grid).first;
//         return ans>=0? ans%MOD:-1;
//     }
// };