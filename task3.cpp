#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cout << "Введите количество чисел и сами числа:\n";
    if (!(cin >> n) || n <= 0) {
        cerr << "Количество чисел должно быть положительным\n";
        return 1;
    }
    vector<double> a(n);
    for (double& x : a)
        if (!(cin >> x)) return 1;

    sort(a.begin(), a.end());
    cout << "После сортировки:";
    for (double x : a) cout << " " << x;
    cout << "\nМедиана: " << a[(n - 1) / 2] << '\n';
    return 0;
}
