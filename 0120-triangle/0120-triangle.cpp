// Optimised Bottom Up :
class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int m =  triangle.size();
        vector<int> dp = triangle[m-1];

        for(int i=m-2; i>=0; i--){
            for(int j=0; j<i+1; j++){
                dp[j] = triangle[i][j] +  min(dp[j],dp[j+1]);
            }
        }

        return dp[0];
    }
};
// Bottom Up :
// class Solution {
// public:
//     int minimumTotal(vector<vector<int>>& triangle) {
//         int m =  triangle.size();
//         vector<vector<int>> dp = triangle;

//         for(int i=m-2; i>=0; i--){
//             for(int j=0; j<i+1; j++){
//                 dp[i][j] += min(dp[i+1][j],dp[i+1][j+1]);
//             }
//         }

//         return dp[0][0];
//     }
// };


// Recursion + Memoization :
// class Solution {
// public:
//     int m;
//     vector<vector<int>> dp;

//     int solve(vector<vector<int>>& triangle, int i, int j) {
//         if (i >= m) return 0;
//         if (dp[i][j] != INT_MAX) return dp[i][j];

//         int d = solve(triangle, i + 1, j);
//         int dr = solve(triangle, i + 1, j + 1);

//         return dp[i][j] = triangle[i][j] + min(d, dr);
//     }

//     int minimumTotal(vector<vector<int>>& triangle) {
//         m = triangle.size();
//         // Use INT_MAX as unvisited sentinel since triangle values can be negative
//         dp.assign(m, vector<int>(m, INT_MAX));
//         return solve(triangle, 0, 0);
//     }
// };
