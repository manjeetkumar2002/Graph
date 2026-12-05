#include<iostream>
#include<vector>
#include<stack>
#include<queue>
using namespace std;
void DFS(int node ,vector<int> adjList[], vector<bool>&visited,stack<int>&s){
    visited[node] = true;

    // visit the neighbours
    for (int j = 0; j < adjList[node].size(); j++)
    {
        if(visited[adjList[node][j]]==0){
            DFS(adjList[node][j],adjList,visited,s);
        }
    }
    // push the node into stack
    s.push(node);
}
vector<int> topoSortDFS(int v,vector<int> adjList[]){
    vector<int> ans;
    vector<bool> visited(v,0);
    stack<int> s;

    for(int i=0;i<visited.size();i++){
        if(!visited[i]){
            DFS(i,adjList,visited,s);
        }
    }

    while(!s.empty()){
        ans.push_back(s.top());
        s.pop();
    }

    return ans;
}
// problem 2 : topoSort using bfs (kahn's algo)
vector<int> topoSortBFS(int v,vector<int> adjList[]){
    queue<int> q;
    vector<int> ans;

    vector<int> indeg(v,0);

    // find the indegrees of all the nodes
    for (int i = 0; i < v; i++)
    {
        for (int j = 0; j < adjList[i].size(); j++)
        {
            indeg[adjList[i][j]]++;
        }
    }
    // push the 0 indegree node to queue

    for (int i = 0; i < indeg.size(); i++)
    {
        if(!indeg[i]){
            q.push(i);
        }
    }

    // apply bfs and find the topological sort
    while(!q.empty()){
        int node = q.front();
        q.pop();

        ans.push_back(node);

        // decrease the indeg of node neighbours
        for (int i = 0; i < adjList[node].size(); i++)
        {
            indeg[adjList[node][i]]--;
            if(!indeg[adjList[node][i]]){
                q.push(adjList[node][i]);
            }
        }
    }

    return ans;
    
}
int main(){
    int vertices = 5;
    vector<int> adjList[5];

    // Add edges for the graph:
    // 0 - 1, 1 - 2, 2 - 0, 2 - 3, 3 - 4
    adjList[0].push_back(1);
    adjList[1].push_back(0);
    adjList[1].push_back(2);
    adjList[2].push_back(1);
    adjList[2].push_back(0);
    adjList[0].push_back(2);
    adjList[2].push_back(3);
    adjList[3].push_back(2);
    adjList[3].push_back(4);
    adjList[4].push_back(3);

    cout<<"Topological Sort : "<<endl;
    vector<int> ans = topoSortDFS(5,adjList);

    for (int i = 0; i < ans.size(); i++)
    {
        cout<<ans[i]<<" ";
    }
    
}