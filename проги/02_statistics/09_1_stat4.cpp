#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>

// k is numbered from 0. Groups have at most five elements.
int Stat4(std::vector<int>& a, int k) {
    int n = (int)a.size();
    if (n <= 5) {
        std::sort(a.begin(), a.end());
        return a[k];
    }

    std::vector<int> B;
    for (int i = 0; i < n; ) {
        int end = i + std::min(5, n - i);
        std::sort(a.begin() + i, a.begin() + end);
        B.push_back(a[i + (end - i) / 2]);
        i = end;
    }
    int M = Stat4(B, (int)B.size() / 2);

    std::vector<int> L, E, R;
    for (int x : a) {
        if (x < M) L.push_back(x);
        else if (x == M) E.push_back(x);
        else R.push_back(x);
    }
    int l = (int)L.size(), e = (int)E.size();
    if (k < l) return Stat4(L, k);
    if (k < l + e) return M;
    return Stat4(R, k - l - e);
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
    int x = Stat4(a, k);
    auto finish = std::chrono::steady_clock::now();
    std::sort(b.begin(), b.end());
    std::cout << "Result: " << x << '\n';
    std::cout << (x == b[k] ? "Correct" : "Incorrect") << '\n';
    std::cout << "Time: " << std::chrono::duration<double>(finish - start).count() << " s\n";
    return x == b[k] ? 0 : 1;
}
