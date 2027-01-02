class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = nums.size();
        int i = n - 2;

        // 1. Find the first decreasing element from the right (pivot)
        while (i >= 0 && nums[i] >= nums[i + 1]) {
            i--;
        }

        // 2. If a pivot exists, find the smallest element > nums[i] on its right and swap
        if (i >= 0) {
            int j = n - 1;
            while (nums[j] <= nums[i]) {
                j--;
            }
            swap(nums[i], nums[j]);
        }

        // 3. Reverse the suffix to get the smallest lexicographical order
        reverse(nums.begin() + i + 1, nums.end());
    }
};
