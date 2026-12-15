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

int fastBST(const vector<int>& p, Table& c, Table& r) {
    int n = int(p.size()) - 1, checks = 0;
    vector<int> prefix(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        prefix[i] = prefix[i - 1] + p[i];
        c[i][i] = p[i];
        r[i][i] = i;
    }
    for (int d = 1; d < n; d++) {
        for (int i = 1; i <= n - d; i++) {
            int j = i + d, best = INT_MAX;
            int left = r[i][j - 1], right = r[i + 1][j];
            for (int k = left; k <= right; k++) {
                int cost = c[i][k - 1] + c[k + 1][j];
                checks++;
                if (cost < best) {
                    best = cost;
                    r[i][j] = k;
                }
            }
            int sum = prefix[j] - prefix[i - 1];
            c[i][j] = best + sum;
        }
    }
    return checks;
}

int main() {
    vector<int> p = {0, 1, 2, 4, 3};
    int n = int(p.size()) - 1;
    Table c(n + 2, vector<int>(n + 1, 0)), r = c;
    int checks = fastBST(p, c, r);
    cout << "Корень: " << char(64 + r[1][n]) << '\n';
    cout << "Среднее число сравнений: " << c[1][n] / 10.0;
    cout << "\nПроверено корней: " << checks << "\nДерево: ";
    printTree(r, 1, n);
    cout << '\n';
    return 0;
}
