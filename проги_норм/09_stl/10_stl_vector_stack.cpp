#include <iostream>
#include <vector>
#include <stack>

int main() {
    std::vector<int> v = {3, 5, 8};
    v.reserve(10);
    v.push_back(12);
    v.insert(v.begin() + 1, 4);
    v.erase(v.begin());
    v[0] = 7;
    std::cout << v.size() << ' ' << v.capacity() << '\n';
    std::cout << v.front() << ' ' << v.back() << '\n';
    v.pop_back();
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';

    std::stack<int, std::vector<int>> s;
    s.push(3); s.push(5); s.push(8);
    while (!s.empty()) {
        std::cout << s.top() << ' ';
        s.pop();
    }
    std::cout << '\n';
}
