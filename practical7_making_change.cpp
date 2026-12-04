// Practical 7: Making Change problem using Dynamic Programming
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, amount;
    cout << "Enter number of coin denominations: ";
    cin >> n;
    if (n <= 0) { cout << "Invalid input.\n"; return 0; }

    vector<int> coins(n);
    cout << "Enter the denominations: ";
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
        if (coins[i] <= 0) { cout << "Coin values must be positive.\n"; return 0; }
    }
    cout << "Enter the amount: ";
    cin >> amount;
    if (amount < 0) { cout << "Invalid amount.\n"; return 0; }

    const int INF = 1000000000;
    vector<int> minCoins(amount + 1, INF), last(amount + 1, -1);
    vector<long long> ways(amount + 1, 0);
    minCoins[0] = 0;
    ways[0] = 1;

    // Minimum number of coins
    for (int a = 1; a <= amount; a++) {
        for (int c : coins) {
            if (c <= a && minCoins[a - c] != INF && minCoins[a - c] + 1 < minCoins[a]) {
                minCoins[a] = minCoins[a - c] + 1;
                last[a] = c;
            }
        }
    }

    // Number of ways to make the amount
    for (int c : coins)
        for (int a = c; a <= amount; a++)
            ways[a] += ways[a - c];

    if (minCoins[amount] == INF) {
        cout << "\nAmount " << amount << " cannot be made with the given coins.\n";
    } else {
        cout << "\nMinimum coins needed = " << minCoins[amount] << "\n";
        cout << "Coins used: ";
        int a = amount;
        while (a > 0) {
            cout << last[a] << " ";
            a -= last[a];
        }
        cout << "\n";
    }
    cout << "Total number of ways to make the amount = " << ways[amount] << "\n";
    return 0;
}
