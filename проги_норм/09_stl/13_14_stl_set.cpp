#include <iostream>
#include <set>

int main() {
    std::set<int> s = {8, 3, 5, 12};
    auto result = s.insert(7);
    std::cout << result.second << '\n';
    auto it = s.find(5);
    if (it != s.end()) {
        auto next = it;
        ++next;
        if (next != s.end()) std::cout << *next << '\n';
        if (it != s.begin()) { --it; std::cout << *it << '\n'; }
    }
    if (!s.empty()) std::cout << *s.begin() << ' ' << *s.rbegin() << '\n';
    auto lower = s.lower_bound(6);
    auto upper = s.upper_bound(7);
    if (lower != s.end()) std::cout << *lower << '\n';
    if (upper != s.end()) std::cout << *upper << '\n';
    s.erase(5);
    for (int x : s) std::cout << x << ' ';
    std::cout << '\n';
}
