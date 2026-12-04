// Practical 11: Floyd-Warshall algorithm (All-Pairs Shortest Path)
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

    const long long INF = 1000000000000LL;
    vector<vector<long long>> d(V, vector<long long>(V, INF));
    for (int i = 0; i < V; i++) d[i][i] = 0;

    cout << "Enter each edge as: u v weight (directed)\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        if (u < 0 || u >= V || v < 0 || v >= V) {
            cout << "Invalid vertex in edge " << i + 1 << ".\n";
            return 0;
        }
        if (w < d[u][v]) d[u][v] = w;
    }

    for (int k = 0; k < V; k++)
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];

    for (int i = 0; i < V; i++) {
        if (d[i][i] < 0) {
            cout << "\nGraph contains a negative weight cycle.\n";
            return 0;
        }
    }

    cout << "\nShortest distance matrix:\n\t";
    for (int j = 0; j < V; j++) cout << j << "\t";
    cout << "\n";
    for (int i = 0; i < V; i++) {
        cout << i << "\t";
        for (int j = 0; j < V; j++) {
            if (d[i][j] >= INF) cout << "INF\t";
            else cout << d[i][j] << "\t";
        }
        cout << "\n";
    }
    return 0;
}
