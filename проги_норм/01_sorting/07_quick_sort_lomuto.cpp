#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

int Partition(int a[], int left, int right) {
    int M = a[right];
    int p = left;
    for (int i = left; i < right; i++) {
        if (a[i] < M) {
            std::swap(a[i], a[p]);
            p++;
        }
    }
    std::swap(a[p], a[right]);
    return p;
}

void QuickSort(int a[], int left, int right) {
    if (left >= right) return;
    int p = Partition(a, left, right);
    QuickSort(a, left, p - 1);
    QuickSort(a, p + 1, right);
}

int main() {
    int n;
    std::cin >> n;
    if (!std::cin || n <= 0) return 0;
    int a[n];
    std::srand(std::time(nullptr));
    for (int i = 0; i < n; i++)
        a[i] = std::rand() % 10000;

    std::clock_t start = std::clock();
    QuickSort(a, 0, n - 1);
    std::clock_t finish = std::clock();

    bool sorted = true;
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) sorted = false;

    if (sorted) std::cout << "Массив отсортирован\n";
    else std::cout << "Ошибка сортировки\n";
    std::cout << "Время: " << double(finish - start) / CLOCKS_PER_SEC << " с\n";
}
