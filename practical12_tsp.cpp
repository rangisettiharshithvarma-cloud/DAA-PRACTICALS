// Practical 12: Travelling Salesman Problem using Dynamic Programming (Held-Karp)
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Enter number of cities (2 to 16): ";
    cin >> n;
    if (n < 2 || n > 16) { cout << "Number of cities must be between 2 and 16.\n"; return 0; }

    vector<vector<int>> cost(n, vector<int>(n));
    cout << "Enter the " << n << "x" << n << " cost matrix (use a large value like 9999 for no road):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> cost[i][j];

    const int INF = 1000000000;
    int FULL = 1 << n;
    vector<vector<int>> dp(FULL, vector<int>(n, INF)), par(FULL, vector<int>(n, -1));
    dp[1][0] = 0;  // start at city 0

    for (int mask = 1; mask < FULL; mask++) {
        if (!(mask & 1)) continue;
        for (int i = 0; i < n; i++) {
            if (!(mask & (1 << i)) || dp[mask][i] >= INF) continue;
            for (int j = 0; j < n; j++) {
                if (mask & (1 << j)) continue;
                int nm = mask | (1 << j);
                int val = dp[mask][i] + cost[i][j];
                if (val < dp[nm][j]) {
                    dp[nm][j] = val;
                    par[nm][j] = i;
                }
            }
        }
    }

    int best = INF, last = -1;
    for (int i = 1; i < n; i++) {
        if (dp[FULL - 1][i] >= INF) continue;
        int total = dp[FULL - 1][i] + cost[i][0];
        if (total < best) { best = total; last = i; }
    }

    if (last == -1) { cout << "No tour exists.\n"; return 0; }

    vector<int> path;
    int mask = FULL - 1, cur = last;
    while (cur != -1) {
        path.push_back(cur);
        int p = par[mask][cur];
        mask ^= (1 << cur);
        cur = p;
    }

    cout << "\nMinimum tour cost = " << best << "\nOptimal tour: ";
    for (int i = (int)path.size() - 1; i >= 0; i--) cout << path[i] << " -> ";
    cout << "0\n";
    return 0;
}
