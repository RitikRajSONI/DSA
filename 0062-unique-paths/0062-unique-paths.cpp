// Bottom up :
class Solution {
public:
    int uniquePaths(int m, int n) {
        if(m==1 || n==1) return 1;
        vector<vector<int>> dp(m,vector<int> (n,0));
        for(int i=1; i<m; i++) dp[i][0] =1;
        for(int j=1; j<n; j++) dp[0][j] =1;

        for(int i=1; i<m; i++){
            for(int j=1; j<n; j++){
                if(i==0 || j==0){
                    dp[i][j]=1;
                }else{
                    dp[i][j]=dp[i-1][j]+dp[i][j-1];
                }
            }
        }

        return dp[m-1][n-1];
    }
};



// Recursion + memoisation
// class Solution {
// public:
//     int dp[100][100]
//     int solve(int m,int n, int i, int j){
//         if(i==m-1 || j==n-1) return 1;

//         if(i>=m || i<0 || j<0 || j>=n) return 0;

//         int r = solve(m,n,i,j+1);
//         int d = solve(m,n,i+1,j);

//         return dp[i][j] = r+d;
//     }
//     int uniquePaths(int m, int n) {
//         memset(dp,-1,sizeof(dp));
//         return solve(m,n,0,0);
//     }
// };