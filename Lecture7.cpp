#include <iostream>
#include <vector>
#include <stack>
#include <queue>
using namespace std;
// problem : check graph is bipartite or not using bfs and dfs

// using bfs (2-coloring algorithm)
// steps : it will look at its all neighbour
// if color is not assigned , assign the opposite color,and push them into the queue
// if color is assign and it is opposite color dont do anything , if color is same then it is not a bipartite graph

bool isBipartite(int v, vector<int> adjList[])
{
    queue<int> q;
    vector<int> color(v, -1);

    for (int i = 0; i < v; i++)
    {

        if (color[i] == -1)
        {
            q.push(i);
            color[i] = 0;
            while (!q.empty())
            {
                int node = q.front();
                q.pop();

                // check the conditions of the neighbours
                for (int j = 0; j < adjList[node].size(); j++)
                { // if color not assigned
                    if (color[adjList[node][j]] == -1)
                    {
                        q.push(adjList[node][j]);
                        color[adjList[node][j]] = !color[node]; // or (color[node]+1)%2
                    }
                    // if color is assign
                    else if (color[adjList[node][j]] == color[node])
                    {
                        return 0;
                    }
                }
            }
        }
    }

    return 1;
}

// using dfs

bool isBip(int node, vector<vector<int>> &adjList, vector<int> &color)
{

    // explore the neighbour and check their colors
    for (int j = 0; j < adjList[node].size(); j++)
    { // color is not assign
        if (color[adjList[node][j]] == -1)
        {
            color[adjList[node][j]] = (color[node] + 1) % 2;
            if (!isBip(adjList[node][j], adjList, color))
            {
                return 0;
            }
        }
        // color is assigned
        else
        {
            if (color[adjList[node][j]] == color[node])
            {
                return 0;
            }
        }
    }
    return 1;
}
bool isBipartite(vector<vector<int>> &adjList)
{
    vector<int> color(adjList.size(), -1);

    for (int i = 0; i < adjList.size(); i++)
    {
        if (color[i] == -1)
        {
            if (!isBip(i, adjList, color))
                return 0;
        }
    }
    return 1;
}