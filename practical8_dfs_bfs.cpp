// Practical 8: Graph representation and searching (DFS and BFS)
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[u] = true;
    cout << u << " ";
    for (int v : adj[u])
        if (!visited[v]) dfs(v, adj, visited);
}

void bfs(int start, const vector<vector<int>>& adj) {
    vector<bool> visited(adj.size(), false);
    queue<int> q;
    visited[start] = true;
    q.push(start);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}

int main() {
    int V, E;
    cout << "Enter number of vertices (numbered 0 to V-1): ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;
    if (V <= 0 || E < 0) { cout << "Invalid input.\n"; return 0; }

    vector<vector<int>> adj(V);
    cout << "Enter each edge as: u v (undirected)\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        if (u < 0 || u >= V || v < 0 || v >= V) {
            cout << "Invalid vertex in edge " << i + 1 << ".\n";
            return 0;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int i = 0; i < V; i++) sort(adj[i].begin(), adj[i].end());

    cout << "\nAdjacency List:\n";
    for (int i = 0; i < V; i++) {
        cout << i << " -> ";
        for (int v : adj[i]) cout << v << " ";
        cout << "\n";
    }

    int start;
    cout << "\nEnter starting vertex: ";
    cin >> start;
    if (start < 0 || start >= V) { cout << "Invalid starting vertex.\n"; return 0; }

    vector<bool> visited(V, false);
    cout << "DFS traversal: ";
    dfs(start, adj, visited);
    cout << "\nBFS traversal: ";
    bfs(start, adj);
    cout << "\n";
    return 0;
}
