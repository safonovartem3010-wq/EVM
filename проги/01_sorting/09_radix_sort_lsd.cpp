#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>


// Nonnegative integers, base 10, stable counting sort by digit.
void DigitSort(std::vector<int>& a) {
    if (a.empty()) return;
    int max = *std::max_element(a.begin(), a.end());
    std::vector<int> b(a.size());
    for (long long p = 1; p <= max; p *= 10) {
        int count[10] = {};
        for (int x : a) ++count[(x / p) % 10];
        for (int i = 1; i < 10; ++i) count[i] += count[i - 1];
        for (int i = (int)a.size() - 1; i >= 0; --i)
            b[--count[(a[i] / p) % 10]] = a[i];
        a.swap(b);
    }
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
    DigitSort(a);
    auto finish = std::chrono::steady_clock::now();

    bool sorted = true;
    for (int i = 1; i < n; ++i)
        if (a[i - 1] > a[i]) sorted = false;

    std::cout << (sorted ? "Sorted" : "Not sorted") << '\n';
    std::cout << "Time: " << std::chrono::duration<double>(finish - start).count()
              << " s\n";
    return sorted ? 0 : 1;
}
