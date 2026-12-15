#include <iostream>
#include <queue>
#include <deque>
#include <vector>
#include <functional>

int main() {
    std::queue<int> q;
    q.push(3); q.push(5); q.push(8);
    std::cout << q.front() << ' ' << q.back() << '\n';
    q.pop();

    std::deque<int> d;
    d.push_front(2); d.push_back(4); d.push_front(1);
    std::cout << d.front() << ' ' << d.back() << '\n';
    d.pop_front(); d.pop_back();
    std::cout << d[0] << '\n';

    std::priority_queue<int> maxHeap;
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
    for (int x : {3, 5, 8}) { maxHeap.push(x); minHeap.push(x); }
    std::cout << maxHeap.top() << ' ' << minHeap.top() << '\n';
    maxHeap.pop(); minHeap.pop();
}
