#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>


// Keys are nonnegative and their range is small.
void CountSort(std::vector<int>& a) {
    if (a.empty()) return;
    int M = *std::max_element(a.begin(), a.end()) + 1;
    std::vector<int> count(M, 0), b(a.size());
    for (int x : a) ++count[x];
    for (int i = 1; i < M; ++i) count[i] += count[i - 1];
    // Traverse from right to left to preserve stability.
    for (int i = (int)a.size() - 1; i >= 0; --i)
        b[--count[a[i]]] = a[i];
    a.swap(b);
}

int main() {
    int n;
    std::cout << "N: ";
    if (!(std::cin >> n) || n < 0) return 1;
    std::vector<int> a(n);
    std::srand((unsigned)std::time(nullptr));
    for (int i = 0; i < n; ++i)
        a[i] = std::rand() % 10000;

    auto start = std::chrono::steady_clock::now();
    CountSort(a);
    auto finish = std::chrono::steady_clock::now();

    bool sorted = true;
    for (int i = 1; i < n; ++i)
        if (a[i - 1] > a[i]) sorted = false;

    std::cout << (sorted ? "Sorted" : "Not sorted") << '\n';
    std::cout << "Time: " << std::chrono::duration<double>(finish - start).count()
              << " s\n";
    return sorted ? 0 : 1;
}
