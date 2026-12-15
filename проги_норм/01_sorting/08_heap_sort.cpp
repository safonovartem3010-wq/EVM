#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

void Heapify(int a[], int i, int n) {
    while (i < n / 2) {
        int j = 2 * i + 1;
        if (j + 1 < n && a[j + 1] > a[j]) j++;
        if (a[i] >= a[j]) break;
        std::swap(a[i], a[j]);
        i = j;
    }
}

void HeapSort(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        Heapify(a, i, n);
    for (int i = n - 1; i > 0; i--) {
        std::swap(a[0], a[i]);
        Heapify(a, 0, i);
    }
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
    HeapSort(a, n);
    std::clock_t finish = std::clock();

    bool sorted = true;
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) sorted = false;

    if (sorted) std::cout << "Массив отсортирован\n";
    else std::cout << "Ошибка сортировки\n";
    std::cout << "Время: " << double(finish - start) / CLOCKS_PER_SEC << " с\n";
}
