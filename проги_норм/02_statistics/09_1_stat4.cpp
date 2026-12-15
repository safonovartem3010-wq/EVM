#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

void SortSmall(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int x = a[i], j = i - 1;
        while (j >= 0 && a[j] > x) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = x;
    }
}

int Stat4(int a[], int n, int k) {
    if (n <= 5) {
        SortSmall(a, n);
        return a[k];
    }

    int g = (n + 4) / 5;
    int B[g];
    for (int i = 0; i < g; i++) {
        int left = 5 * i;
        int right = std::min(left + 5, n);
        SortSmall(a + left, right - left);
        B[i] = a[left + (right - left) / 2];
    }
    int M = Stat4(B, g, g / 2);

    int L[n], R[n];
    int l = 0, e = 0, r = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] < M) L[l++] = a[i];
        else if (a[i] == M) e++;
        else R[r++] = a[i];
    }
    if (k < l) return Stat4(L, l, k);
    if (k < l + e) return M;
    return Stat4(R, r, k - l - e);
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
    int x = Stat4(a, n, k);
    std::clock_t finish = std::clock();

    std::sort(b, b + n);
    std::cout << "Ответ: " << x << '\n';
    if (x == b[k]) std::cout << "Верно\n";
    else std::cout << "Ошибка\n";
    std::cout << "Время: " << double(finish - start) / CLOCKS_PER_SEC << " с\n";
}
