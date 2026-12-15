#include <algorithm>

// Первый элемент >= x (или n).
int lower(const int* a, int n, int x) {
    int left = 0, right = n;
    while (left < right) {
        int mid = left + (right-left)/2;
        if (a[mid] < x) left = mid + 1;
        else right = mid;
    }
    return left;
}

// Первый элемент > x (или n).
int upper(const int* a, int n, int x) {
    int left = 0, right = n;
    while (left < right) {
        int mid = left + (right-left)/2;
        if (a[mid] <= x) left = mid + 1;
        else right = mid;
    }
    return left;
}

// Поиск элемента: индекс или -1.
int search(const int* a, int n, int x) {
    int i = lower(a, n, x);
    if (i < n && a[i] == x) return i;
    return -1;
}

void example() {
    int a[] = {1, 2, 2, 2, 4};
    int l = lower(a, 5, 2);              // 1
    int r = upper(a, 5, 2);              // 4
    int count = r - l;                   // 3
    int *p = std::lower_bound(a, a+5, 2);
    int *q = std::upper_bound(a, a+5, 2);
    bool found = std::binary_search(a, a+5, 2);
}
