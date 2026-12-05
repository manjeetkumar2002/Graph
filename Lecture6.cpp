// problem : cycle detection using the dfs and bfs(kahn's algorithm)
#include<iostream>
#include<vector>
#include<queue>
using namespace std;

// method 1
bool DFS(int node,vector<int> adjList[],vector<int>& path){

    path[node] = true;

    for (int j = 0; j < adjList[node].size(); j++)
    {
        // if its neigbour already being visited in the current path cycle is present
        if(path[adjList[node][j]]){
            return 1;
        }

        if(DFS(adjList[node][j],adjList,path)){
            return true;
        }
    }
    path[node] = false;
    return 0;
}
// method 2 : optimize code using visited array
bool DFS(int node,vector<int> adjList[],vector<int>& path,vector<int>&visited){

    path[node] = true;
    visited[node] = true;
    for (int j = 0; j < adjList[node].size(); j++)
    {
        // if its neigbour already being visited in the current path cycle is present
        if(path[adjList[node][j]]){
            return 1;
        }
        if(visited[adjList[node][j]]){
            continue;
        }
        if(DFS(adjList[node][j],adjList,path,visited))
        return true;
    }
    path[node] = false;
    return 0;
}

bool isCycleDFS(int v,vector<int> adjList[]){
    vector<int> visited(v, 0);
    vector<int> path(v, 0);
    bool hasCycle = false;

    // Check every component so disconnected cycles are also detected.
    for(int node = 0; node < v; node++){
        if(!visited[node] && DFS(node,adjList,path, visited)){ // method 2
            hasCycle = true;
            break;
        }
    }

    return hasCycle;
}

// using kahn's algo
bool BFS(int v,vector<int> adjList[]){
    queue<int> q;
    vector<int> ans;
    vector<int> indeg(v,0);
    // find the indeg of all the nodes
    for(int i=0;i<v;i++)
    for(int j=0;j<adjList[i].size();j++)
    indeg[adjList[i][j]]++;

    for (int  i = 0; i < indeg.size(); i++)
    {
        if(!indeg[i])
        q.push(i);
    }
    
    while(!q.empty()){
        int node = q.front();
        ans.push_back(node);
        q.pop();

        // decrease the indegrees
        for (int i = 0; i < adjList[node].size(); i++)
        {
            indeg[adjList[node][i]]--;
            if(!indeg[adjList[node][i]])
            q.push(adjList[node][i]);
        }
        
    }

    if(ans.size()!=v){
        // cycle present
        return 1;
    }
    else{
        return 0;
    }
}