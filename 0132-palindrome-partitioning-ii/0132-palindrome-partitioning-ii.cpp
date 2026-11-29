// Bottom Up :
class Solution {
public:
    int minCut(string s) {
        int n= s.size();
        vector<vector<bool>> isP(n,vector<bool>(n,false));
        for(int i=0; i<n; i++) isP[i][i]=true;
        for(int L=2; L<=n; L++){
            for(int i=0; i+L-1<n; i++){
                int j= i+L-1;
                if(s[i]==s[j]){
                    if(L==2){
                        isP[i][j]= true;
                    }else{
                        isP[i][j] = isP[i+1][j-1];
                    }
                }
            }
        }

        vector<int> dp(n,INT_MAX);
        dp[0]=0;
        for(int i=0; i<n; i++){
            if(isP[0][i]==true){
                dp[i]=0;
            }else{
                for(int k=0; k<i; k++){
                    if(isP[k+1][i]==true){
                        dp[i] = min(dp[i], 1+dp[k]);
                    }
                }
            }
        }
        return dp[n-1];
    }
};



// Recursion + Memoization
// class Solution {
// public:
//     vector<vector<int>> dp;
//     int solve(string& s, int i, int j, vector<vector<bool>>& isP){
//         if(i>=j) return 0;
        
//         if(isP[i][j]==true) return 0;
        
//         if(dp[i][j]!=-1) return dp[i][j];

//         int cuts=INT_MAX;

//         for(int k=i; k<j; k++){
//             int temp = 1 + solve(s,i,k,isP) + solve(s,k+1,j,isP);

//             cuts = min(cuts,temp);
//         }
//         return dp[i][j] = cuts;
//     }
//     int minCut(string s) {
//         int n= s.size();
//         dp.resize(n,vector<int>(n,-1));
//         vector<vector<bool>> isP(n,vector<bool>(n,false));
//         for(int i=0; i<n; i++) isP[i][i]=true;
//         for(int L=2; L<=n; L++){
//             for(int i=0; i+L-1<n; i++){
//                 int j= i+L-1;
//                 if(s[i]==s[j]){
//                     if(L==2){
//                         isP[i][j]= true;
//                     }else{
//                         isP[i][j] = isP[i+1][j-1];
//                     }
//                 }
//             }
//         }
//         return solve(s,0,n-1,isP);
//     }
// };

