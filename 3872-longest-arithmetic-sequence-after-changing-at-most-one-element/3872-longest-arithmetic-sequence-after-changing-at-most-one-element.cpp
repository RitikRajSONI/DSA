class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size(), m = n + 1;
        vector<double> d(m, NAN);  // sentinels
        for (int i = 1; i < n; i++)
            d[i] = nums[i] - nums[i - 1];

        vector<int> left(m, 1), right(m, 1);
        for (int i = 1; i < m; i++)
            if (d[i] == d[i - 1])
                left[i] = left[i - 1] + 1;
        for (int i = m - 2; i >= 0; i--)
            if (d[i] == d[i + 1])
                right[i] = right[i + 1] + 1;

        int ans = ranges::max(left) + 1;  // a run and one free difference
        for (int i = 1; i < m - 2; i++) {
            double s = d[i] + d[i + 1];  // i replaced: both difs become s / 2
            int l = 2 * d[i - 1] == s ? left[i - 1] : 0;
            int r = 2 * d[i + 2] == s ? right[i + 2] : 0;
            ans = max(ans, l + 2 + r);
        }

        return min(ans, n - 1) + 1;
    }
};