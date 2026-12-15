#include <algorithm>
#include <numeric>
#include <vector>

void example() {
    std::vector<int> v = {1, 3, 2, 3};
    std::vector<int> b(4);
    auto p = std::find(v.begin(), v.end(), 3);  // Первый равный
    auto q = std::find_if(v.begin(), v.end(), [](int x) { return x>2; });
    int n = std::count(v.begin(), v.end(), 3);
    int m = std::count_if(v.begin(), v.end(), [](int x) { return x>2; });
    std::copy(v.begin(), v.end(), b.begin());
    std::transform(v.begin(), v.end(), b.begin(), [](int x) { return x*2; });
    int s = 0;
    std::for_each(v.begin(), v.end(), [&s](int x) { s+=x; });
    std::reverse(v.begin(), v.end());
    std::sort(v.begin(), v.end());
    auto l = std::lower_bound(v.begin(), v.end(), 3);
    auto r = std::upper_bound(v.begin(), v.end(), 3);
    bool ok = std::binary_search(v.begin(), v.end(), 3);
    int sum = std::accumulate(v.begin(), v.end(), 0);
    v.erase(std::remove(v.begin(), v.end(), 3), v.end());
    // remove_if — аналогично, но с условием.
}
