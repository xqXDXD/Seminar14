#include <iostream>
#include <vector>
#include <iomanip>
#include <climits>
using namespace std;

using Table = vector<vector<int>>;

void printTree(const Table& r, int i, int j) {
    if (i > j) return;
    int k = r[i][j];
    cout << char('A' + k - 1);
    if (i == j) return;
    cout << "(";
    printTree(r, i, k - 1);
    cout << ",";
    printTree(r, k + 1, j);
    cout << ")";
}

int optimalBST(const vector<int>& p, Table& c, Table& r) {
    int n = int(p.size()) - 1, checks = 0;
    for (int i = 1; i <= n; i++) {
        c[i][i] = p[i];
        r[i][i] = i;
    }
    for (int d = 1; d < n; d++) {
        for (int i = 1; i <= n - d; i++) {
            int j = i + d, best = INT_MAX;
            for (int k = i; k <= j; k++) {
                int cost = c[i][k - 1] + c[k + 1][j];
                checks++;
                if (cost < best) {
                    best = cost;
                    r[i][j] = k;
                }
            }
            int sum = 0;
            for (int s = i; s <= j; s++) sum += p[s];
            c[i][j] = best + sum;
        }
    }
    return checks;
}

void printTables(const Table& c, const Table& r, int n) {
    cout << fixed << setprecision(1);
    for (int t = 0; t < 2; t++) {
        cout << (t == 0 ? "C" : "R") << " ";
        for (int j = 0; j <= n; j++) cout << setw(5) << j;
        cout << '\n';
        for (int i = 1; i <= n + 1; i++) {
            cout << i << " ";
            for (int j = 0; j <= n; j++) {
                cout << setw(5);
                if (j < i - 1 + t) cout << " ";
                else if (t == 0) cout << c[i][j] / 10.0;
                else cout << r[i][j];
            }
            cout << '\n';
        }
    }
}

int main() {
    vector<int> p = {0, 1, 2, 4, 3};
    int n = int(p.size()) - 1;
    Table c(n + 2, vector<int>(n + 1, 0)), r = c;
    int checks = optimalBST(p, c, r);
    printTables(c, r, n);
    cout << "Среднее число сравнений: " << c[1][n] / 10.0;
    cout << "\nПроверено корней: " << checks << "\nДерево: ";
    printTree(r, 1, n);
    cout << '\n';
    return 0;
}
