#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>


void Heapify(std::vector<int>& a, int i, int n) {
    while (i < n / 2) {
        int j = 2 * i + 1;
        if (j + 1 < n && a[j + 1] > a[j]) ++j;
        if (a[i] >= a[j]) break;
        std::swap(a[i], a[j]);
        i = j;
    }
}

void HeapSort(std::vector<int>& a) {
    int n = (int)a.size();
    for (int i = n / 2 - 1; i >= 0; --i) Heapify(a, i, n);
    for (int i = n - 1; i > 0; --i) {
        std::swap(a[0], a[i]);
        Heapify(a, 0, i);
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
    HeapSort(a);
    auto finish = std::chrono::steady_clock::now();

    bool sorted = true;
    for (int i = 1; i < n; ++i)
        if (a[i - 1] > a[i]) sorted = false;

    std::cout << (sorted ? "Sorted" : "Not sorted") << '\n';
    std::cout << "Time: " << std::chrono::duration<double>(finish - start).count()
              << " s\n";
    return sorted ? 0 : 1;
}
