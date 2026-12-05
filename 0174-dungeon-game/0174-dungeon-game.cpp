// Bottom Up:
class Solution {
public:
    
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m =dungeon.size();
        int n =dungeon[0].size();
        vector<vector<int>> dp(m,vector<int> (n,1e9));
        for(int i=m-1; i>=0; i--){
            for(int j=n-1; j>=0; j--){
                if(i==m-1 && j==n-1){
                    if(dungeon[i][j]>0)
                        dp[i][j]=1;
                    else
                        dp[i][j] = abs(dungeon[i][j])+1;
                }else{
                    int d = i+1<m? dp[i+1][j]:1e9;
                    int r = j+1<n? dp[i][j+1]:1e9;

                    int res = min(d,r) - dungeon[i][j];

                    dp[i][j] = res>0? res:1;
                }
            }
        }
        return dp[0][0];
    }
};



// Recursion + Memoization :
// class Solution {
// public:
//     int m,n;
//     int dp[200][200];
//     int solve(int i, int j, vector<vector<int>>& dungeon){
//         if(i>=m || j>=n) return 1e9;
//         if(dp[i][j]!=-1) return dp[i][j];

//         if(i==m-1 && j==n-1){
//             if(dungeon[i][j]>0) return 1;
//             return abs(dungeon[i][j])+1; 
//         }

//         int d = solve(i+1,j,dungeon);
//         int r = solve(i,j+1,dungeon);
//         int res = min(d,r) - dungeon[i][j];

//         return dp[i][j] = res>0? res:1; 
//     }
//     int calculateMinimumHP(vector<vector<int>>& dungeon) {
//         m =dungeon.size();
//         n =dungeon[0].size();
//         memset(dp,-1,sizeof(dp));
//         return solve(0,0,dungeon);
//     }
// };






// Brute Force :
// class Solution {
// public:
//     int m,n;
//     unordered_map<string,bool> mp;
//     bool CS(int health, int i ,int j, vector<vector<int>>& dungeon){
//         if(i>=m || j>=n) return false;

        
//         health+=dungeon[i][j]; 
//         if(health<=0) return false;

//         if(i==m-1 && j==n-1) return true;
        
//         string k = to_string(i)+"_"+to_string(j)+"_"+to_string(health);
//         if(mp.find(k)!=mp.end()) return mp[k];
        
//         return mp[k] = CS(health,i+1,j,dungeon) || CS(health,i,j+1,dungeon);
//     }
//     int calculateMinimumHP(vector<vector<int>>& dungeon) {
//         m = dungeon.size();
//         n = dungeon[0].size();

//         int l=1,r=4*1e7;
//         int res=4*1e7;

//         while(l<=r){
//             int mid=l+(r-l)/2;
//             mp.clear();
//             if(CS(mid,0,0,dungeon)){
//                 res=mid;
//                 r=mid-1;
//             }else{
//                 l=mid+1;
//             }
//         }

//         return res;
//     }
// };