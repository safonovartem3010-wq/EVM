#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>


void BubbleSort(std::vector<int>& a) {
    int n = (int)a.size();
    for (int pass = 0; pass < n - 1; ++pass)
        for (int i = 0; i < n - 1; ++i)
            if (a[i] > a[i + 1]) std::swap(a[i], a[i + 1]);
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
    BubbleSort(a);
    auto finish = std::chrono::steady_clock::now();

    bool sorted = true;
    for (int i = 1; i < n; ++i)
        if (a[i - 1] > a[i]) sorted = false;

    std::cout << (sorted ? "Sorted" : "Not sorted") << '\n';
    std::cout << "Time: " << std::chrono::duration<double>(finish - start).count()
              << " s\n";
    return sorted ? 0 : 1;
}
