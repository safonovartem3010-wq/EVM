#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>


// Nonnegative integers; split into digit groups, then recurse.
void MSD(std::vector<int>& a, long long p) {
    if (a.size() <= 1 || p == 0) return;
    std::vector<int> group[10];
    for (int x : a) group[(x / p) % 10].push_back(x);
    int k = 0;
    for (int i = 0; i < 10; ++i) {
        MSD(group[i], p / 10);
        for (int x : group[i]) a[k++] = x;
    }
}

void DigitSort(std::vector<int>& a) {
    if (a.empty()) return;
    int max = *std::max_element(a.begin(), a.end());
    long long p = 1;
    while (p * 10 <= max) p *= 10;
    MSD(a, p);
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
