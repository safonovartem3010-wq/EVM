#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>


// Both boundaries are inclusive; the pivot is a[right].
int Partition(std::vector<int>& a, int left, int right) {
    int M = a[right];
    int p = left;
    for (int i = left; i < right; ++i) {
        if (a[i] < M) {
            std::swap(a[i], a[p]);
            ++p;
        }
    }
    std::swap(a[p], a[right]);
    return p;
}

void QuickSortRec(std::vector<int>& a, int left, int right) {
    if (left >= right) return;
    int p = Partition(a, left, right);
    QuickSortRec(a, left, p - 1);
    QuickSortRec(a, p + 1, right);
}

void QuickSort(std::vector<int>& a) {
    QuickSortRec(a, 0, (int)a.size() - 1);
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
    QuickSort(a);
    auto finish = std::chrono::steady_clock::now();

    bool sorted = true;
    for (int i = 1; i < n; ++i)
        if (a[i - 1] > a[i]) sorted = false;

    std::cout << (sorted ? "Sorted" : "Not sorted") << '\n';
    std::cout << "Time: " << std::chrono::duration<double>(finish - start).count()
              << " s\n";
    return sorted ? 0 : 1;
}
