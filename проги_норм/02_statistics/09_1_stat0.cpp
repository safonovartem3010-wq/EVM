#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

int Stat0(int a[], int n, int k) {
    std::sort(a, a + n);
    return a[k];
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
    int x = Stat0(a, n, k);
    std::clock_t finish = std::clock();

    std::sort(b, b + n);
    std::cout << "Ответ: " << x << '\n';
    if (x == b[k]) std::cout << "Верно\n";
    else std::cout << "Ошибка\n";
    std::cout << "Время: " << double(finish - start) / CLOCKS_PER_SEC << " с\n";
}
