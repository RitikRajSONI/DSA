class Solution {
public:
    vector<vector<int>> dirs = {{0,1},{1,0}};
    int m,n;
    vector<int> BFS(vector<vector<int>>& land, int x, int y){
        queue<pair<int,int>> q;
        q.push({x,y});
        land[x][y]=0;
        int i1=x,j1=y;
        while(!q.empty()){
            int s=q.size();
            int i = q.front().first;
            int j = q.front().second;
            i1=i,j1=j;
            q.pop();
            for(auto dir:dirs){
                int i_=i+dir[0];
                int j_=j+dir[1];
                if(i_>=0 && i_<m && j_>=0 && j_<n && land[i_][j_]==1){
                    land[i_][j_]=0;
                    q.push({i_,j_});
                }
            }
        }

        return {x,y,i1,j1};
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        m=land.size();
        n=land[0].size();
        vector<vector<int>> ans;
        for(int i=0; i<m; i++){
            for(int j=0; j<n; j++){
                if(land[i][j]==1){
                    ans.push_back(BFS(land,i,j));
                }
            }
        }
        return ans;
    }
};