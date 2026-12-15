#include <omp.h>
#include <string.h>

void merge(int *a, int n, int *b, int m, int *t) {
    int i = 0, j = 0, k = 0;
    while (i < n && j < m)
        t[k++] = (a[i] <= b[j]) ? a[i++] : b[j++];
    while (i < n) t[k++] = a[i++];
    while (j < m) t[k++] = b[j++];
}

void Sort1(int *a, int n, int *t) {
    if (n <= 1) return;
    int k = n / 2;
    Sort1(a, k, t);
    Sort1(a + k, n - k, t + k);
    merge(a, k, a + k, n - k, t);
    memcpy(a, t, n * sizeof *a);
}

// Рекурсивное слияние: параллельны две верхние половины.
void Sort1_OMP(int *m, int n, int *t) {
    if (n <= 1) return;
    int k = n / 2;
    #pragma omp parallel sections
    {
        #pragma omp section
        { Sort1(m, k, t); }
        #pragma omp section
        { Sort1(m + k, n - k, t + k); }
    }
    merge(m, k, m + k, n - k, t);
    memcpy(m, t, n * sizeof *m);
}

// Без рекурсии: параллельны независимые слияния на каждом проходе.
void Sort2_OMP(int *m, int n, int *t) {
    for (int k = 1; k < n; k *= 2) {
        #pragma omp parallel for
        for (int i = 0; i < n - k; i += 2 * k) {
            int k2 = n - i - k < k ? n - i - k : k;
            merge(m + i, k, m + i + k, k2, t + i);
            memcpy(m + i, t + i, (k + k2) * sizeof *m);
        }
    }
}
// t — отдельный буфер из n элементов. Размеры не переполняют int.
