// BFS Graph traversal
#include<vector>
#include<iostream>
#include<queue>
using namespace std;
// problem 1 : BFS
vector<int> BFSGraph(int V,vector<int> adj[]){
    queue<int> q;
    vector<bool> visited(V);
    vector<int> result;
    q.push(0);
    visited[0] = true;

    while(!q.empty()){
        int node = q.front();
        result.push_back(node);
        q.pop();

        // visit the unvisited neighbours
        for (int neighbour:adj[node])
        {   
            if(!visited[neighbour]){
                q.push(neighbour);
                visited[neighbour] = true;
            }
        }
        
    }
    return result;
}
// problem 2 : DFS
void DFS(int node,vector<int> adj[],vector<bool>&visited,vector<int>&result){
    visited[node] = true;
    result.push_back(node);

    // visit the univisted neighbours
    for (int neighbour:adj[node])
    {   
        if(!visited[neighbour]){
           DFS(neighbour,adj,visited,result);
        }
    }
}
vector<int> DFSGraph(int V,vector<int> adj[]){
    vector<int> result;
    vector<bool> visited(V);
    DFS(0,adj,visited,result);
    return result;
}
int main(){
    int V = 9;
    vector<int> adj[V] = {{1,2},{0,5,7},{0,3,4},{2},{2},{1,6},{5,8},{1,8},{6,7}};
    vector<int> bfs = BFSGraph(V,adj);
    cout<<"BFS Traversal : ";
    for(int i=0;i<bfs.size();i++){
        cout<<bfs[i]<< " ";
    }
    cout<<endl;
    cout<<"DFS Traversal : ";
    vector<int> dfs = DFSGraph(V,adj);
    for(int i=0;i<dfs.size();i++){
        cout<<dfs[i]<< " ";
    }
}