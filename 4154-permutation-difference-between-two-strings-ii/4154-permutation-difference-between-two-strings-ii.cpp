// T.C: O(n) 
// S.C: O(n)
class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        int n=s.size();
        unordered_map<char,vector<int>> mps;
        unordered_map<char,vector<int>> mpt;
        for(int i=0; i<n; i++){
            mps[s[i]].push_back(i);
            mpt[t[i]].push_back(i);
        }

        long long ans=0;
        for(auto& [chr,arr]:mps){
            for(int i=0; i<arr.size(); i++){
                ans+=abs(arr[i]-mpt[chr][i]);
            }
        }

        return ans;
    }
};