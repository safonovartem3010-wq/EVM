#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

void Merge(int a[], int b[], int left, int mid, int right) {
    int i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (a[i] <= a[j]) b[k++] = a[i++];
        else b[k++] = a[j++];
    }
    while (i < mid) b[k++] = a[i++];
    while (j < right) b[k++] = a[j++];
    for (int i = left; i < right; i++) a[i] = b[i];
}

void MergeSort(int a[], int b[], int n) {
    for (int k = 1; k < n; k *= 2) {
        for (int left = 0; left < n; left += 2 * k) {
            int mid = std::min(left + k, n);
            int right = std::min(mid + k, n);
            if (mid < right) Merge(a, b, left, mid, right);
        }
        if (k > n / 2) break;
    }
}

int main() {
    int n;
    std::cin >> n;
    if (!std::cin || n <= 0) return 0;
    int a[n], b[n];
    std::srand(std::time(nullptr));
    for (int i = 0; i < n; i++)
        a[i] = std::rand() % 10000;

    std::clock_t start = std::clock();
    MergeSort(a, b, n);
    std::clock_t finish = std::clock();

    bool sorted = true;
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) sorted = false;

    if (sorted) std::cout << "Массив отсортирован\n";
    else std::cout << "Ошибка сортировки\n";
    std::cout << "Время: " << double(finish - start) / CLOCKS_PER_SEC << " с\n";
}
