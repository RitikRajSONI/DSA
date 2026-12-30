// T.C: O(n) 
// S.C: O(1)
class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        int n = s.size();
        vector<int> posS[26], posT[26];
        
        
        for (int i = 0; i < n; i++) {
            posS[s[i] - 'a'].push_back(i);
            posT[t[i] - 'a'].push_back(i);
        }
        
        long long ans = 0;
       
        for (int c = 0; c < 26; c++) {
            for (int i = 0; i < posS[c].size(); i++) {
                ans += abs(posS[c][i] - posT[c][i]);
            }
        }
        
        return ans;
    }
};


// T.C: O(n) 
// S.C: O(n)
// class Solution {
// public:
//     long long findPermutationDifference(string s, string t) {
//         int n=s.size();
//         unordered_map<char,vector<int>> mps;
//         unordered_map<char,vector<int>> mpt;
//         for(int i=0; i<n; i++){
//             mps[s[i]].push_back(i);
//             mpt[t[i]].push_back(i);
//         }

//         long long ans=0;
//         for(auto& [chr,arr]:mps){
//             for(int i=0; i<arr.size(); i++){
//                 ans+=abs(arr[i]-mpt[chr][i]);
//             }
//         }

//         return ans;
//     }
// };