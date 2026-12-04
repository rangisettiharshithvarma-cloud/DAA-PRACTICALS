// Practical 6: Matrix Chain Multiplication using Dynamic Programming
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

void printParens(const vector<vector<int>>& s, int i, int j) {
    if (i == j) { cout << "A" << i; return; }
    cout << "(";
    printParens(s, i, s[i][j]);
    printParens(s, s[i][j] + 1, j);
    cout << ")";
}

int main() {
    int n;
    cout << "Enter number of matrices: ";
    cin >> n;
    if (n <= 0) { cout << "Invalid input.\n"; return 0; }

    vector<long long> p(n + 1);
    cout << "Enter " << n + 1 << " dimensions (matrix Ai has size p[i-1] x p[i]): ";
    for (int i = 0; i <= n; i++) cin >> p[i];

    vector<vector<long long>> m(n + 1, vector<long long>(n + 1, 0));
    vector<vector<int>> s(n + 1, vector<int>(n + 1, 0));

    for (int L = 2; L <= n; L++) {
        for (int i = 1; i <= n - L + 1; i++) {
            int j = i + L - 1;
            m[i][j] = LLONG_MAX;
            for (int k = i; k < j; k++) {
                long long cost = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (cost < m[i][j]) {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    cout << "\nMinimum number of scalar multiplications = " << m[1][n] << "\n";
    cout << "Optimal parenthesization: ";
    printParens(s, 1, n);
    cout << "\n";
    return 0;
}
