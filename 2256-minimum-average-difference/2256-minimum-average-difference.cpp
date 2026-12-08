class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long leftSum = 0;
        long long totalSum = 0;
        
        for (int x : nums) {
            totalSum += x;
        }
        
        long long minDiff = LLONG_MAX;
        int minIndex = 0;
        
        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            long long rightSum = totalSum - leftSum;
            
            long long leftAvg = leftSum / (i + 1);
            // If i == n - 1, right side has 0 elements, so rightAvg is 0
            long long rightAvg = (i == n - 1) ? 0 : rightSum / (n - i - 1);
            
            long long diff = abs(leftAvg - rightAvg);
            
            if (diff < minDiff) {
                minDiff = diff;
                minIndex = i;
            }
        }
        
        return minIndex;
    }
};
