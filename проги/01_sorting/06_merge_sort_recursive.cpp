#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>


// [left, mid) and [mid, right) are sorted.
void Merge(std::vector<int>& a, std::vector<int>& b,
           int left, int mid, int right) {
    int i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (a[i] <= a[j]) b[k++] = a[i++];
        else b[k++] = a[j++];
    }
    while (i < mid) b[k++] = a[i++];
    while (j < right) b[k++] = a[j++];
    for (int t = left; t < right; ++t) a[t] = b[t];
}

void MergeSortRec(std::vector<int>& a, std::vector<int>& b, int left, int right) {
    if (right - left <= 1) return;
    int mid = left + (right - left) / 2;
    MergeSortRec(a, b, left, mid);
    MergeSortRec(a, b, mid, right);
    Merge(a, b, left, mid, right);
}

void MergeSort(std::vector<int>& a) {
    std::vector<int> b(a.size());
    MergeSortRec(a, b, 0, (int)a.size());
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
    MergeSort(a);
    auto finish = std::chrono::steady_clock::now();

    bool sorted = true;
    for (int i = 1; i < n; ++i)
        if (a[i - 1] > a[i]) sorted = false;

    std::cout << (sorted ? "Sorted" : "Not sorted") << '\n';
    std::cout << "Time: " << std::chrono::duration<double>(finish - start).count()
              << " s\n";
    return sorted ? 0 : 1;
}
