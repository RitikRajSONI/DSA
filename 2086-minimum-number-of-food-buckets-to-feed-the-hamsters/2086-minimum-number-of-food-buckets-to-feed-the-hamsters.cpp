class Solution {
public:
    int minimumBuckets(string hms) {
        int n = hms.size();
        int cnt = 0;

        for (int i = 0; i < n; i++) {
            if (hms[i] == 'H') {
                // 1. Check if already fed by a bucket placed to the left
                if (i > 0 && hms[i - 1] == 'B') {
                    continue;
                }
                // 2. Greedily place a bucket to the right so it can potentially feed i + 2
                if (i + 1 < n && hms[i + 1] == '.') {
                    hms[i + 1] = 'B';
                    cnt++;
                }
                // 3. Otherwise, place a bucket to the left
                else if (i > 0 && hms[i - 1] == '.') {
                    hms[i - 1] = 'B';
                    cnt++;
                }
                // 4. Nowhere to place a bucket
                else {
                    return -1;
                }
            }
        }
        return cnt;
    }
};
