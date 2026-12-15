#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

void BubbleSort(int a[], int n) {
    for (int k = 0; k < n - 1; k++)
        for (int i = 0; i < n - 1; i++)
            if (a[i] > a[i + 1]) std::swap(a[i], a[i + 1]);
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
    BubbleSort(a, n);
    std::clock_t finish = std::clock();

    bool sorted = true;
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) sorted = false;

    if (sorted) std::cout << "Массив отсортирован\n";
    else std::cout << "Ошибка сортировки\n";
    std::cout << "Время: " << double(finish - start) / CLOCKS_PER_SEC << " с\n";
}
