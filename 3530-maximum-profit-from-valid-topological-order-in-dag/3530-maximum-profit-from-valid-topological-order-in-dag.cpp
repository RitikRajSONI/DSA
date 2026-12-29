// Optimal:
class Solution {
public:
    // DP table to store max profit for each subset of visited nodes (up to 2^22 states)
    int memo[1<<22];

    int solve(int mask, int& n, vector<int>& prereq, vector<int>& score){
        // Base case: all nodes are visited -> mask = 1111....(n times) = (2^n) - 1
        if(mask == (1<<n)-1) return 0;
        
        // Return already computed result for the current subset of visited nodes
        if(memo[mask]!=-1) return memo[mask];
        
        // 1-based position of the next node to be placed in topological order
        // pos = no. of visited nodes + 1 (__builtin_popcount counts set bits / 1s in mask)
        int pos = __builtin_popcount(mask)+1;
        int best = 0;

        // Try picking every node 'i' as the next node in the topological order
        for(int i=0; i<n; i++){
            // Skip if the i-th node is already visited (i-th bit in mask is 1)
            if(mask & (1<<i)) continue;

            // Skip if node 'i' has any unvisited prerequisites
            // (mask & prereq[i]) == prereq[i] is true only when all required prerequisite bits are 1 in mask
            if((mask & prereq[i]) != prereq[i]){
                continue;
            }

            // Recurse with node 'i' marked as visited (mask | (1<<i)) and track max profit
            // No backtracking needed since mask is passed by value and prereq doesn't change
            best = max(best, score[i]*pos + solve(mask|(1<<i), n, prereq, score));
        }

        // Memoize and return the best profit achievable from this mask state
        return memo[mask] = best;
    }

    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // Initialize only the required 2^n states in DP table with -1 (faster than memset on 1<<22)
        fill(memo, memo + (1<<n), -1);

        // prereq[v] = bitmask where u-th bit is 1 if edge u -> v exists (u must be visited before v)
        vector<int> prereq(n, 0);

        // Build prerequisite bitmask for each node
        for(auto &edge : edges){
            int u = edge[0];
            int v = edge[1];
            prereq[v] |= (1<<u);
        }

        // Start recursion with mask = 0 (no nodes visited yet)
        return solve(0, n, prereq, score);
    }
};


// Recusrsion + Memoization :
// class Solution {
// public:
//     // DP table to store max profit for each subset of visited nodes (up to 2^22 states)
//     int memo[1<<22];

//     int solve(int mask, int& n, vector<int>& indeg, unordered_map<int,vector<int>>& adj, vector<int>& score){
//         // Base case: all nodes are visited -> mask = 1111....(n times) = (2^n) - 1
//         if(mask == (1<<n)-1) return 0;
        
//         // Return already computed result for the current subset of visited nodes
//         if(memo[mask]!=-1) return memo[mask];
        
//         // 1-based position of the next node to be placed in topological order
//         // pos = no. of visited nodes + 1 (__builtin_popcount counts set bits / 1s in mask)
//         int pos = __builtin_popcount(mask)+1;
//         int best = 0;

//         // Try picking every node 'i' as the next node in the topological order
//         for(int i=0; i<n; i++){
//             // Skip if the i-th node is already visited (i-th bit in mask is 1)
//             if(mask & (1<<i)) continue;

//             // Skip if node 'i' still has unvisited prerequisites (in-degree > 0)
//             if(indeg[i]!=0){
//                 continue;
//             }

//             // Simulate visiting node 'i': reduce in-degree of all its neighbors
//             for(auto v:adj[i]){
//                 indeg[v]--;
//             }

//             // Recurse with node 'i' marked as visited (mask | (1<<i)) and track max profit
//             best = max(best, score[i]*pos + solve(mask|(1<<i),n,indeg,adj,score));
            
//             // Backtrack: restore in-degree of neighbors before trying the next candidate node
//             for(auto v:adj[i]){
//                 indeg[v]++;
//             }
//         }

//         // Memoize and return the best profit achievable from this mask state
//         return memo[mask] = best;
//     }

//     int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
//         // Initialize DP table with -1 (unvisited states)
//         memset(memo,-1,sizeof(memo));

//         unordered_map<int,vector<int>> adj;
//         vector<int> indeg(n,0);

//         // Build adjacency list and compute initial in-degree for each node
//         for(auto &edge:edges){
//             int u = edge[0];
//             int v = edge[1];
//             adj[u].push_back(v);
//             indeg[v]++;
//         }

//         // Start recursion with mask = 0 (no nodes visited yet)
//         return solve(0,n,indeg,adj,score);
//     }
// };
