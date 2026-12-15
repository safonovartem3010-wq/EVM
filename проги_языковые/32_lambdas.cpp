#include <algorithm>
#include <vector>

void captures() {
    auto sum = [](int a, int b) { return a+b; };
    int k = 3;
    auto f = [k](int x) { return x+k; };    // Копия
    auto g = [&k]() { ++k; };              // Ссылка
    auto h = [k]() mutable { return ++k; };
    int z = sum(2, 3);
    g();
    // [=] — по значению, [&] — по ссылке.
    // [=,&k], [&,k] — смешанный захват; [this] — указатель на объект.
    int (*p)(int) = [](int x) { return x*x; };
}

void stl_example() {
    std::vector<int> v = {1, -2, 3, 4};
    int k = 2, s = 0;
    std::sort(v.begin(), v.end(), [](int a, int b) { return a>b; });
    auto it = std::find_if(v.begin(), v.end(), [k](int x) { return x>k; });
    std::for_each(v.begin(), v.end(), [&s](int x) { s+=x; });
    std::transform(v.begin(), v.end(), v.begin(), [](int x) { return 2*x; });
    v.erase(std::remove_if(v.begin(), v.end(), [](int x) { return x<0; }), v.end());
}
