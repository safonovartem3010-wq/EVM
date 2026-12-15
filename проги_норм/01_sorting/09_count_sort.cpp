#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

// Ключи от 0 до M-1.
void CountSort(int a[], int n, int M) {
    int b[M], r[n];
    for (int i = 0; i < M; i++) b[i] = 0;
    for (int i = 0; i < n; i++) b[a[i]]++;
    for (int j = 1; j < M; j++) b[j] += b[j - 1];
    for (int i = n - 1; i >= 0; i--) r[--b[a[i]]] = a[i];
    for (int i = 0; i < n; i++) a[i] = r[i];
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
    CountSort(a, n, 10000);
    std::clock_t finish = std::clock();

    bool sorted = true;
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) sorted = false;

    if (sorted) std::cout << "Массив отсортирован\n";
    else std::cout << "Ошибка сортировки\n";
    std::cout << "Время: " << double(finish - start) / CLOCKS_PER_SEC << " с\n";
}
