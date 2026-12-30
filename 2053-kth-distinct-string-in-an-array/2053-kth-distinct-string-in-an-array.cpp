class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        if(k>arr.size()) return "";

        unordered_map<string,int> mp;
        for(auto& str:arr){
            mp[str]++;
        }

        // checkout:
        for(auto& str:arr){
            if(mp[str]==1){
                k--;
                if(k==0){
                    return str;
                }
            }
        }

        return "";
    }
};