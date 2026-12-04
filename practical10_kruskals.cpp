// Practical 10: Kruskal's algorithm for Minimum Spanning Tree
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

int findSet(vector<int>& parent, int x) {
    if (parent[x] != x) parent[x] = findSet(parent, parent[x]);
    return parent[x];
}

int main() {
    int V, E;
    cout << "Enter number of vertices (numbered 0 to V-1): ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;
    if (V <= 0 || E < 0) { cout << "Invalid input.\n"; return 0; }

    vector<Edge> edges(E);
    cout << "Enter each edge as: u v weight (undirected)\n";
    for (int i = 0; i < E; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        if (edges[i].u < 0 || edges[i].u >= V || edges[i].v < 0 || edges[i].v >= V) {
            cout << "Invalid vertex in edge " << i + 1 << ".\n";
            return 0;
        }
    }

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });

    vector<int> parent(V), rnk(V, 0);
    for (int i = 0; i < V; i++) parent[i] = i;

    vector<Edge> mst;
    int total = 0;
    for (const Edge& e : edges) {
        int a = findSet(parent, e.u), b = findSet(parent, e.v);
        if (a != b) {
            if (rnk[a] < rnk[b]) swap(a, b);
            parent[b] = a;
            if (rnk[a] == rnk[b]) rnk[a]++;
            mst.push_back(e);
            total += e.w;
            if ((int)mst.size() == V - 1) break;
        }
    }

    if ((int)mst.size() != V - 1) {
        cout << "\nGraph is not connected, so no spanning tree exists.\n";
        return 0;
    }

    cout << "\nEdges in the Minimum Spanning Tree (Kruskal's):\n";
    cout << "Edge\tWeight\n";
    for (const Edge& e : mst) cout << e.u << " - " << e.v << "\t" << e.w << "\n";
    cout << "Total weight of MST = " << total << "\n";
    return 0;
}
