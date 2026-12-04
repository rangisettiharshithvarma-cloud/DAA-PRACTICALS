// Practical 9: Prim's algorithm for Minimum Spanning Tree
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int V, E;
    cout << "Enter number of vertices (numbered 0 to V-1): ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;
    if (V <= 0 || E < 0) { cout << "Invalid input.\n"; return 0; }

    const int INF = 1000000000;
    vector<vector<int>> g(V, vector<int>(V, INF));
    cout << "Enter each edge as: u v weight (undirected)\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (u < 0 || u >= V || v < 0 || v >= V) {
            cout << "Invalid vertex in edge " << i + 1 << ".\n";
            return 0;
        }
        if (w < g[u][v]) { g[u][v] = w; g[v][u] = w; }
    }

    vector<int> key(V, INF), parent(V, -1);
    vector<bool> inMST(V, false);
    key[0] = 0;
    int total = 0, count = 0;

    for (int it = 0; it < V; it++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!inMST[i] && (u == -1 || key[i] < key[u])) u = i;
        if (key[u] == INF) break;  // graph is disconnected
        inMST[u] = true;
        count++;
        total += key[u];
        for (int v = 0; v < V; v++)
            if (!inMST[v] && g[u][v] < key[v]) {
                key[v] = g[u][v];
                parent[v] = u;
            }
    }

    if (count < V) {
        cout << "\nGraph is not connected, so no spanning tree exists.\n";
        return 0;
    }

    cout << "\nEdges in the Minimum Spanning Tree (Prim's):\n";
    cout << "Edge\tWeight\n";
    for (int v = 1; v < V; v++)
        cout << parent[v] << " - " << v << "\t" << g[parent[v]][v] << "\n";
    cout << "Total weight of MST = " << total << "\n";
    return 0;
}
