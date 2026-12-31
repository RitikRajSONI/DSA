// Optimal Solution:
// Approach: Flat adjacency vector + Quickselect (std::nth_element)
// Time Complexity: O(N + E) average & worst-case (via Introselect)
// Space Complexity: O(N + E)
class Solution {
public:
    int maxStarSum(vector<int>& vals, vector<vector<int>>& edges, int k) {
        int n = vals.size();
        
        // A valid star graph can have 0 edges, so the baseline maximum is the largest single node value
        int ans = *max_element(vals.begin(), vals.end());
        
        // If no edges exist or k == 0, we cannot add any neighbor values
        if (edges.empty() || k == 0) return ans;

        // 1. Store only strictly positive neighbor values in a flat vector
        // (Negative or zero neighbor values never increase the star sum)
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            if (vals[v] > 0) adj[u].push_back(vals[v]);
            if (vals[u] > 0) adj[v].push_back(vals[u]);
        }

        // 2. Evaluate each node 'i' as the center of a star graph
        for (int i = 0; i < n; i++) {
            // We can pick at most k positive neighbors
            int limit = min(k, (int)adj[i].size());
            
            // Only partition if there are more than k positive neighbors:
            // nth_element places the k largest values in indices [0 ... k-1] in O(deg(i)) time
            if ((int)adj[i].size() > k) {
                nth_element(adj[i].begin(), adj[i].begin() + k, adj[i].end(), greater<int>());
            }

            // Sum the center node value and its top 'limit' positive neighbors
            int cursum = vals[i];
            for (int j = 0; j < limit; j++) {
                cursum += adj[i][j];
            }
            
            // Update global maximum star sum
            ans = max(ans, cursum);
        }

        return ans;
    }
};


// Optimised Brute Force:
// Approach: Vector of Max-Heaps (eliminates hash table overhead from unordered_map)
// Time Complexity: O(N + E log E)
// Space Complexity: O(N + E)
// class Solution {
// public:
//     int maxStarSum(vector<int>& vals, vector<vector<int>>& edges, int k) {
//         // Find the maximum single-node value to cover 0-edge star graphs
//         int mxval = INT_MIN;
//         for (auto& val : vals) mxval = max(mxval, val);
//         if (edges.size() == 0) return mxval;

//         // Direct index-based vector of max-heaps for O(1) node access
//         vector<priority_queue<int>> adj(vals.size());
//         for (auto& edge : edges) {
//             int u = edge[0];
//             int v = edge[1];
//             // Filter out non-positive neighbors early
//             if (vals[v] > 0) adj[u].push(vals[v]);
//             if (vals[u] > 0) adj[v].push(vals[u]);
//         }

//         int ans = mxval;
//         // Try every node 'i' as the star center
//         for (int i = 0; i < vals.size(); i++) {
//             int cursum = vals[i];
//             int rem = k; // Local counter so each star center gets up to k neighbors
            
//             // Greedily add the largest available positive neighbors
//             while (!adj[i].empty() && rem > 0) {
//                 int u = adj[i].top();
//                 adj[i].pop();
//                 cursum += u;
//                 rem--;
//             }

//             ans = max(ans, cursum);
//         }

//         return ans;
//     }
// };


// Brute Force:
// Approach: Hash Map of Max-Heaps
// Time Complexity: O(N + E log E) with extra hashing & bucket allocation overhead
// Space Complexity: O(N + E)
// class Solution {
// public:
//     int maxStarSum(vector<int>& vals, vector<vector<int>>& edges, int k) {
//         // Baseline answer for isolated nodes or graphs with no edges
//         int mxval=INT_MIN;
//         for(auto& val:vals) mxval=max(mxval,val);
//         if(edges.size()==0) return mxval;

//         // Map each node to a max-heap of its positive neighbor values
//         unordered_map<int,priority_queue<int>> adj;
//         for(auto& edge:edges){
//             int u=edge[0];
//             int v=edge[1];
//             if(vals[v]>0) adj[u].push(vals[v]);
//             if(vals[u]>0) adj[v].push(vals[u]);
//         }

//         int ans=mxval;
//         // Evaluate each node as the star center
//         for(int i = 0; i < vals.size(); i++){
//             int cursum = vals[i];
//             int rem = k; // Track remaining neighbor picks for node 'i'
            
//             // Pop up to k largest positive neighbors from the heap
//             while(!adj[i].empty() && rem > 0){
//                 int u = adj[i].top();
//                 adj[i].pop();
//                 cursum += u;
//                 rem--;
//             }

//             ans = max(ans, cursum);
//         }

//         return ans;
//     }
// };
