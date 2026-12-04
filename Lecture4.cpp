// problem 1: cycle detection in undirected graph using dfs and bfs
#include<vector>
#include<iostream>
#include<queue>
using namespace std;
bool DFS(int node,int parent,vector<int> adjList[],vector<int>&visited){
    // Mark the current node as visited.
    visited[node] = true;
    // Explore all neighbors of the current node.
    for(size_t j=0;j<adjList[node].size();j++){
        // Skip the parent node because it is the neighbor from which we arrived.
        if(adjList[node][j]==parent) continue;

        // A visited neighbor other than the parent indicates that a cycle exists.
        if(visited[adjList[node][j]]){
            return 1;
        }

        if(DFS(adjList[node][j],node,adjList,visited)){
            return 1;
        }
    }

    return 0;
}
// using the dfs
bool isCycleDFS(int v,vector<int> adjList[]){
    vector<int> visited(v, 0);
    bool hasCycle = false;

    // Check every component so disconnected cycles are also detected.
    for(int node = 0; node < v; node++){
        if(!visited[node] && DFS(node, -1, adjList, visited)){
            hasCycle = true;
            break;
        }
    }

    return hasCycle;
}

bool BFS(int vertex,vector<int>adjList[],vector<int>&visited){
    queue<pair<int,int>>q;

    q.push(make_pair(vertex,-1));
    visited[vertex] = true;

    while(!q.empty()){
        int node = q.front().first;
        int parent = q.front().second;

        q.pop();

        // visit the neighbours

        for (size_t i = 0; i < adjList[node].size(); i++)
        {
            if(parent == adjList[node][i]) continue;
            // cycle detection
            if(visited[adjList[node][i]]){
                return true;
            }

            visited[adjList[node][i]] = true;
            q.push(make_pair(adjList[node][i],node));
        }
        
    }

    return false;
}
// using the bfs
bool isCycleBFS(int v,vector<int> adjList[]){
    vector<int> visited(v, 0);
    bool hasCycle = false;

    // Check every component so disconnected cycles are also detected.
    for(int node = 0; node < v; node++){
        if(!visited[node] && BFS(node, adjList,visited)){
            hasCycle = true;
            break;
        }
    }

    return hasCycle;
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

    cout << "DFS: " << (isCycleDFS(vertices, adjList) ? "Cycle detected" : "No cycle found") << endl;
    cout << "BFS: " << (isCycleBFS(vertices, adjList) ? "Cycle detected" : "No cycle found") << endl;

    return 0;
}

