class Solution {
public:
    vector<int> getnsl(vector<int> arr,int n){ 
        vector<int> res(n);
        stack<int> st;
        for(int i=0; i<n; i++){
            if(st.empty()){
                res[i]=-1;
            }else{
                while(!st.empty() && arr[i]<=arr[st.top()]) 
                    st.pop();

                res[i]=st.empty()? -1:st.top();
            }
            st.push(i);
        }
        return res;
    }

    vector<int> getnsr(vector<int> arr,int n){
        vector<int> res(n);
        stack<int> st;
        for(int i=n-1; i>=0; i--){
            if(st.empty()){
                res[i]=n;
            }else{
                while(!st.empty() && arr[i]<arr[st.top()]) 
                    st.pop();

                res[i]=st.empty()? n:st.top();
            }
            st.push(i);
        }
        return res;
    }

    vector<int> getngl(vector<int> arr,int n){ 
        vector<int> res(n);
        stack<int> st;
        for(int i=0; i<n; i++){
            if(st.empty()){
                res[i]=-1;
            }else{
                while(!st.empty() && arr[i]>=arr[st.top()]) 
                    st.pop();

                res[i]=st.empty()? -1:st.top();
            }
            st.push(i);
        }
        return res;
    }

    vector<int> getngr(vector<int> arr,int n){
        vector<int> res(n);
        stack<int> st;
        for(int i=n-1; i>=0; i--){
            if(st.empty()){
                res[i]=n;
            }else{
                while(!st.empty() && arr[i]>arr[st.top()]) 
                    st.pop();

                res[i]=st.empty()? n:st.top();
            }
            st.push(i);
        }
        return res;
    }

    long long subArrayRanges(vector<int>& nums) {
        int n=nums.size();
        vector<int> nsl=getnsl(nums,n);
        vector<int> nsr=getnsr(nums,n);
        vector<int> ngl=getngl(nums,n);
        vector<int> ngr=getngr(nums,n);
        long long res=0;
        for(int i=0; i<nums.size(); i++){
            long long ls=i-nsl[i];
            long long rs=nsr[i]-i;
            long long smaller=ls*rs*nums[i];

            long long lg=i-ngl[i];
            long long rg=ngr[i]-i;
            long long greater=lg*rg*nums[i];

            res+=(greater-smaller);
        }
        return res;
    }
};