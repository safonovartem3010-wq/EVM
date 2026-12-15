#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

// Неотрицательные целые числа, основание 10.
void MSD(int a[], int n, long long p) {
    if (n <= 1 || p == 0) return;
    int b[10] = {}, start[10], pos[10];
    int r[n];
    for (int i = 0; i < n; i++) b[(a[i] / p) % 10]++;
    start[0] = 0;
    for (int j = 1; j < 10; j++) start[j] = start[j - 1] + b[j - 1];
    for (int j = 0; j < 10; j++) pos[j] = start[j];
    for (int i = 0; i < n; i++) r[pos[(a[i] / p) % 10]++] = a[i];
    for (int i = 0; i < n; i++) a[i] = r[i];
    for (int j = 0; j < 10; j++)
        if (b[j] > 1) MSD(a + start[j], b[j], p / 10);
}

void DigitSort(int a[], int n) {
    if (n <= 1) return;
    int m = a[0];
    for (int i = 1; i < n; i++) if (a[i] > m) m = a[i];
    long long p = 1;
    while (p * 10 <= m) p *= 10;
    MSD(a, n, p);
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
    DigitSort(a, n);
    std::clock_t finish = std::clock();

    bool sorted = true;
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) sorted = false;

    if (sorted) std::cout << "Массив отсортирован\n";
    else std::cout << "Ошибка сортировки\n";
    std::cout << "Время: " << double(finish - start) / CLOCKS_PER_SEC << " с\n";
}
