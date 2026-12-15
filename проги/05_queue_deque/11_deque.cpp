#include <iostream>
#include <cassert>
#include <stdexcept>
class DequeFixed {
private:
    static const int C = 5;
    int a[C];
    int head;
    int n;
public:
    DequeFixed();
    bool empty() const;
    bool filled() const;
    int size() const;
    void clear();
    void push_front(int x);
    void push_back(int x);
    int front() const;
    int back() const;
    void pop_front();
    void pop_back();
};

DequeFixed::DequeFixed() : head(0), n(0) {}
bool DequeFixed::empty() const { return n == 0; }
bool DequeFixed::filled() const { return n == C; }
int DequeFixed::size() const { return n; }
void DequeFixed::clear() { head = n = 0; }
void DequeFixed::push_back(int x) {
    if (filled()) throw std::overflow_error("full");
    a[(head + n) % C] = x;
    ++n;
}
int DequeFixed::front() const { if (empty()) throw std::out_of_range("empty"); return a[head]; }
int DequeFixed::back() const { if (empty()) throw std::out_of_range("empty"); return a[(head + n - 1) % C]; }
void DequeFixed::pop_front() { if (empty()) throw std::out_of_range("empty"); head = (head + 1) % C; --n; }
void DequeFixed::pop_back() { if (empty()) throw std::out_of_range("empty"); --n; }
void DequeFixed::push_front(int x)
{
    if (n == C)
        throw std::overflow_error("deque is full");
    head = (head == 0) ? C - 1 : head - 1;
    a[head] = x;
    ++n;
}

class DequeLinked {
private:
    struct Node {
        int value;
        Node* prev;
        Node* next;
    };
    Node* first;
    Node* last;
    int n;
public:
    DequeLinked();
    ~DequeLinked();
    DequeLinked(const DequeLinked&) = delete;
    DequeLinked& operator=(const DequeLinked&) = delete;
    bool empty() const;
    int size() const;
    void clear();
    void push_front(int x);
    void push_back(int x);
    int front() const;
    int back() const;
    void pop_front();
    void pop_back();
};

DequeLinked::DequeLinked() : first(nullptr), last(nullptr), n(0) {}
DequeLinked::~DequeLinked() { clear(); }
bool DequeLinked::empty() const { return first == nullptr; }
int DequeLinked::size() const { return n; }
void DequeLinked::clear() { while (!empty()) pop_front(); }
void DequeLinked::push_front(int x) {
    Node* p = new Node{x, nullptr, first};
    if (first != nullptr) first->prev = p;
    else last = p;
    first = p;
    ++n;
}
void DequeLinked::push_back(int x) {
    Node* p = new Node{x, last, nullptr};
    if (last != nullptr) last->next = p;
    else first = p;
    last = p;
    ++n;
}
int DequeLinked::front() const { if (empty()) throw std::out_of_range("empty"); return first->value; }
int DequeLinked::back() const { if (empty()) throw std::out_of_range("empty"); return last->value; }
void DequeLinked::pop_front() {
    if (empty()) throw std::out_of_range("empty");
    Node* p = first;
    first = first->next;
    if (first != nullptr) first->prev = nullptr;
    else last = nullptr;
    delete p;
    --n;
}
void DequeLinked::pop_back()
{
    if (last == nullptr)
        throw std::out_of_range("empty deque");
    Node* old = last;
    last = old->prev;
    if (last != nullptr)
        last->next = nullptr;
    else
        first = nullptr;
    delete old;
    --n;
}

int main() {
    DequeFixed a;
    DequeLinked b;
    a.push_back(2); b.push_back(2);
    a.push_front(1); b.push_front(1);
    a.push_back(3); b.push_back(3);
    assert(a.front() == b.front() && a.back() == b.back());
    a.pop_back(); b.pop_back();
    a.pop_front(); b.pop_front();
    assert(a.front() == 2 && b.front() == 2);
    std::cout << a.front() << ' ' << b.front() << '\n';
}
