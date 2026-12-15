#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> direct(const vector<int>& a, const vector<int>& b) {
    vector<int> c;
    for (int x : a) {
        for (int y : b) {
            if (x == y) {
                c.push_back(x);
                break;
            }
        }
    }
    return c;
}

vector<int> intersection(vector<int> a, vector<int> b) {
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    vector<int> c;
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] < b[j]) i++;
        else if (a[i] > b[j]) j++;
        else {
            c.push_back(a[i]);
            i++;
            j++;
        }
    }
    return c;
}

void print(const vector<int>& c) {
    if (c.empty()) cout << "пустое множество";
    for (int x : c) cout << x << " ";
    cout << '\n';
}

int main() {
    int n, m;
    cout << "Введите размеры и элементы двух множеств без повторов:\n";
    if (!(cin >> n >> m) || n < 0 || m < 0) return 1;
    vector<int> a(n), b(m);
    for (int& x : a) if (!(cin >> x)) return 1;
    for (int& x : b) if (!(cin >> x)) return 1;
    cout << "Грубая сила: ";
    print(direct(a, b));
    cout << "С предварительной сортировкой: ";
    print(intersection(a, b));
    return 0;
}
