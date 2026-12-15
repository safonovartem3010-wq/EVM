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

void MergeSort(std::vector<int>& a) {
    int n = (int)a.size();
    std::vector<int> b(n);
    for (int k = 1; k < n; ) {
        int left = 0;
        while (left < n) {
            int mid = left + std::min(k, n - left);
            int right = mid + std::min(k, n - mid);
            if (mid < right) Merge(a, b, left, mid, right);
            left = right;
        }
        if (k > n / 2) break;
        k *= 2;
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
