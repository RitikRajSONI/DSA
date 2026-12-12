class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n=nums.size();
        int mxe1=INT_MIN;
        int mxe2=INT_MIN;

        for(auto x:nums){
            int val = abs(x);
            if(val>=mxe1){
                mxe2=mxe1;
                mxe1=val;
            }else if(val>mxe2){
                mxe2=val;
            }
        }

        return 1LL * mxe1*mxe2*100000;
    }
};


// class Solution {
// public:
//     long long maxProduct(vector<int>& nums) {
//         int n=nums.size();
//         for(int i=0; i<n; i++){
//             val=abs(val);
//         }
//         sort(nums.begin(),nums.end());
//         return 1LL * nums[n-1]*nums[n-2]*max(nums[n-3],100000);
//     }
// };