#include <iostream>
#include <list>
#include <forward_list>
#include <iterator>
#include <algorithm>

int main() {
    std::list<int> l = {3, 5, 8};
    l.push_front(1); l.push_back(10);
    auto it = l.begin();
    ++it;
    it = l.insert(it, 2);
    it = l.erase(it);
    for (int x : l) std::cout << x << ' ';
    std::cout << '\n';
    l.pop_front(); l.pop_back();

    std::forward_list<int> f = {3, 5, 8};
    f.insert_after(f.before_begin(), 1);
    f.erase_after(f.begin());
    for (int x : f) std::cout << x << ' ';
    std::cout << '\n';

    std::list<int> result;
    std::copy(l.begin(), l.end(), std::back_inserter(result));
    std::copy(l.begin(), l.end(), std::front_inserter(result));
    std::copy(l.begin(), l.end(), std::inserter(result, result.begin()));
}
