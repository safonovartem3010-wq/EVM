#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

// Ключи от 0 до 9999.
int CStat(int a[], int n, int k) {
    int b[10000] = {};
    for (int i = 0; i < n; i++) b[a[i]]++;
    int s = 0;
    for (int j = 0; j < 10000; j++) {
        s += b[j];
        if (s > k) return j;
    }
    return -1;
}

int main() {
    int n, k;
    std::cin >> n >> k;
    if (!std::cin || n <= 0 || k < 0 || k >= n) return 0;
    int a[n], b[n];
    std::srand(std::time(nullptr));
    for (int i = 0; i < n; i++) {
        a[i] = std::rand() % 10000;
        b[i] = a[i];
    }

    std::clock_t start = std::clock();
    int x = CStat(a, n, k);
    std::clock_t finish = std::clock();

    std::sort(b, b + n);
    std::cout << "Ответ: " << x << '\n';
    if (x == b[k]) std::cout << "Верно\n";
    else std::cout << "Ошибка\n";
    std::cout << "Время: " << double(finish - start) / CLOCKS_PER_SEC << " с\n";
}
