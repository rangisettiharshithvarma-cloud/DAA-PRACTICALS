// Practical 5: 0/1 Knapsack problem using Dynamic Programming
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;
    if (n <= 0) { cout << "Invalid number of items.\n"; return 0; }

    vector<int> wt(n + 1), val(n + 1);
    cout << "Enter weight and value of each item:\n";
    for (int i = 1; i <= n; i++) {
        cout << "Item " << i << " (weight value): ";
        cin >> wt[i] >> val[i];
    }
    cout << "Enter knapsack capacity: ";
    cin >> W;
    if (W < 0) { cout << "Invalid capacity.\n"; return 0; }

    vector<vector<int>> K(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            K[i][w] = K[i - 1][w];
            if (wt[i] <= w)
                K[i][w] = max(K[i][w], val[i] + K[i - 1][w - wt[i]]);
        }
    }

    cout << "\nDP Table:\n";
    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) cout << K[i][w] << "\t";
        cout << "\n";
    }

    cout << "\nMaximum value = " << K[n][W] << "\n";
    cout << "Items selected: ";
    int w = W;
    for (int i = n; i >= 1; i--) {
        if (K[i][w] != K[i - 1][w]) {
            cout << i << " ";
            w -= wt[i];
        }
    }
    cout << "\n";
    return 0;
}
