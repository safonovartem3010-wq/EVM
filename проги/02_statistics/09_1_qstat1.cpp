#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>

int QStat1(const std::vector<int>& a, int k) {
    if (a.size() == 1) return a[0];
    int M = a.back();
    std::vector<int> L, E, R;
    for (int x : a) {
        if (x < M) L.push_back(x);
        else if (x == M) E.push_back(x);
        else R.push_back(x);
    }
    int l = (int)L.size(), e = (int)E.size();
    if (k < l) return QStat1(L, k);
    if (k < l + e) return M;
    return QStat1(R, k - l - e);
}

int main() {
    int n, k;
    std::cout << "N and k (0 <= k < N): ";
    if (!(std::cin >> n >> k) || n <= 0 || k < 0 || k >= n) return 1;
    std::vector<int> a(n);
    std::srand((unsigned)std::time(nullptr));
    for (int i = 0; i < n; ++i) a[i] = std::rand() % 10000;
    std::vector<int> b = a;
    auto start = std::chrono::steady_clock::now();
    int x = QStat1(a, k);
    auto finish = std::chrono::steady_clock::now();
    std::sort(b.begin(), b.end());
    std::cout << "Result: " << x << '\n';
    std::cout << (x == b[k] ? "Correct" : "Incorrect") << '\n';
    std::cout << "Time: " << std::chrono::duration<double>(finish - start).count() << " s\n";
    return x == b[k] ? 0 : 1;
}
