#include <algorithm>
#include <cstdlib>
#include <functional>

// Функциональный объект — объект класса с operator().
struct ModLess {
    int N;
    ModLess(int n) : N(n) {} // n > 0
    bool operator()(int a, int b) const { return a%N < b%N; }
};

// Компаратор для qsort.
int cmp(const void *p, const void *q) {
    int a = *(const int*)p, b = *(const int*)q;
    return (a>b)-(a<b);
}
// void qsort(void *base, size_t n, size_t size,
//            int (*cmp)(const void*, const void*));

void example() {
    int a[] = {7, 2, 4, 1};
    ModLess f(5);
    bool ok = f(7, 4); // true
    std::qsort(a, 4, sizeof(a[0]), cmp); // Сортировка C
    std::sort(a, a+4);                  // Сортировка C++
    std::sort(a, a+4, ModLess(5));
    std::sort(a, a+4, std::greater<int>());
    std::stable_sort(a, a+4);
}
// qsort: <0, 0, >0; sort: bool, строгий порядок (не <=).
