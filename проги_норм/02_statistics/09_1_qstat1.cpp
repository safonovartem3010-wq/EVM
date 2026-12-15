#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

int QStat1(int a[], int n, int k) {
    if (n == 1) return a[0];
    int M = a[n - 1];
    int L[n], R[n];
    int l = 0, e = 0, r = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] < M) L[l++] = a[i];
        else if (a[i] == M) e++;
        else R[r++] = a[i];
    }
    if (k < l) return QStat1(L, l, k);
    if (k < l + e) return M;
    return QStat1(R, r, k - l - e);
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
    int x = QStat1(a, n, k);
    std::clock_t finish = std::clock();

    std::sort(b, b + n);
    std::cout << "Ответ: " << x << '\n';
    if (x == b[k]) std::cout << "Верно\n";
    else std::cout << "Ошибка\n";
    std::cout << "Время: " << double(finish - start) / CLOCKS_PER_SEC << " с\n";
}
