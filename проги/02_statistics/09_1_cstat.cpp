#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>

// Nonnegative keys with a small range.
int CStat(const std::vector<int>& a, int k) {
    int M = *std::max_element(a.begin(), a.end()) + 1;
    std::vector<int> count(M, 0);
    for (int x : a) ++count[x];
    int sum = 0;
    for (int i = 0; i < M; ++i) {
        sum += count[i];
        if (sum > k) return i;
    }
    return -1;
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
    int x = CStat(a, k);
    auto finish = std::chrono::steady_clock::now();
    std::sort(b.begin(), b.end());
    std::cout << "Result: " << x << '\n';
    std::cout << (x == b[k] ? "Correct" : "Incorrect") << '\n';
    std::cout << "Time: " << std::chrono::duration<double>(finish - start).count() << " s\n";
    return x == b[k] ? 0 : 1;
}
