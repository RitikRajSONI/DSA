// Optimal Approach :
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();
        vector<vector<int>> ans;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 0 || (i > 0 && land[i - 1][j] == 1)) {
                    continue;
                }

                int r2 = i, c2 = j;
                while (r2 + 1 < m && land[r2 + 1][j] == 1) r2++;
                while (c2 + 1 < n && land[i][c2 + 1] == 1) c2++;

                ans.push_back({i, j, r2, c2});
                j = c2;
            }
        }
        return ans;
    }
};



// BFS Approach :
// class Solution {
// public:
//     // Use a lightweight C-style array instead of a 2D vector to avoid heap allocations
//     int dirs[2][2] = {{0, 1}, {1, 0}};
//     int m, n;

//     vector<int> BFS(vector<vector<int>>& land, int x, int y) {
//         queue<pair<int, int>> q;
//         q.push({x, y});
//         land[x][y] = 0;
//         int i1 = x, j1 = y;

//         while (!q.empty()) {
//             // Structured binding avoids repetitive q.front() calls
//             auto [i, j] = q.front();
//             q.pop();
//             i1 = i;
//             j1 = j;

//             for (int d = 0; d < 2; d++) {
//                 int i_ = i + dirs[d][0];
//                 int j_ = j + dirs[d][1];
//                 // Only upper bounds need checking since offsets are non-negative
//                 if (i_ < m && j_ < n && land[i_][j_] == 1) {
//                     land[i_][j_] = 0;
//                     q.push({i_, j_});
//                 }
//             }
//         }
//         return {x, y, i1, j1};
//     }

//     vector<vector<int>> findFarmland(vector<vector<int>>& land) {
//         m = land.size();
//         n = land[0].size();
//         vector<vector<int>> ans;

//         for (int i = 0; i < m; i++) {
//             for (int j = 0; j < n; j++) {
//                 if (land[i][j] == 1) {
//                     ans.push_back(BFS(land, i, j));
//                 }
//             }
//         }
//         return ans;
//     }
// };
