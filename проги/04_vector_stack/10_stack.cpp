#include <iostream>
#include <cassert>
#include <stdexcept>
#include <climits>
#include <utility>
#include <vector>

class StackFixed {
private:
    int a[5];
    int n;

public:
    StackFixed();
    int size() const;
    bool empty() const;
    void clear();
    void push(int x);
    int top() const;
    void pop();
};

StackFixed::StackFixed() : n(0) {}
int StackFixed::size() const { return n; }
bool StackFixed::empty() const { return n == 0; }
void StackFixed::clear() { n = 0; }
int StackFixed::top() const { if (empty()) throw std::out_of_range("empty"); return a[n - 1]; }
void StackFixed::pop() { if (empty()) throw std::out_of_range("empty"); --n; }
void StackFixed::push(int x) {
    if (n < 5) {
        a[n] = x;
        n++;
    }
}

class StackDynamicArray {
private:
    int* a;
    int n;
    int cap;

public:
    StackDynamicArray();
    ~StackDynamicArray();
    StackDynamicArray(const StackDynamicArray& other);
    StackDynamicArray& operator=(const StackDynamicArray& other);

    int size() const;
    int capacity() const;
    bool empty() const;
    void clear();
    void push(int x);
    int top() const;
    void pop();
};

StackDynamicArray::StackDynamicArray() : a(nullptr), n(0), cap(0) {}
StackDynamicArray::~StackDynamicArray() { delete[] a; }
StackDynamicArray::StackDynamicArray(const StackDynamicArray& other)
    : a(new int[other.cap]), n(other.n), cap(other.cap) {
    for (int i = 0; i < n; ++i) a[i] = other.a[i];
}
StackDynamicArray& StackDynamicArray::operator=(const StackDynamicArray& other) {
    if (this != &other) {
        StackDynamicArray tmp(other);
        std::swap(a, tmp.a);
        std::swap(n, tmp.n);
        std::swap(cap, tmp.cap);
    }
    return *this;
}
int StackDynamicArray::size() const { return n; }
int StackDynamicArray::capacity() const { return cap; }
bool StackDynamicArray::empty() const { return n == 0; }
void StackDynamicArray::clear() { n = 0; }
int StackDynamicArray::top() const { if (empty()) throw std::out_of_range("empty"); return a[n - 1]; }
void StackDynamicArray::pop() { if (empty()) throw std::out_of_range("empty"); --n; }
void StackDynamicArray::push(int x) {
    if (n == cap) {
        if (cap > (INT_MAX - 1) / 2) throw std::length_error("too large");
        int newCap = 2 * cap + 1;
        int* b = new int[newCap];

        for (int i = 0; i < n; i++)
            b[i] = a[i];

        delete[] a;
        a = b;
        cap = newCap;
    }

    a[n] = x;
    n++;
}

class StackVector {
    std::vector<int> data;
public:
    bool empty() const { return data.empty(); }
    int size() const { return (int)data.size(); }
    void clear() { data.clear(); }
    void push(int x) { data.push_back(x); }
    int top() const { if (empty()) throw std::out_of_range("empty"); return data.back(); }
    void pop() { if (empty()) throw std::out_of_range("empty"); data.pop_back(); }
};

class StackLinked {
    struct Node { int value; Node* next; };
    Node* first = nullptr;
    int n = 0;
public:
    StackLinked() = default;
    StackLinked(const StackLinked&) = delete;
    StackLinked& operator=(const StackLinked&) = delete;
    ~StackLinked() { clear(); }
    bool empty() const { return first == nullptr; }
    int size() const { return n; }
    void push(int x) { first = new Node{x, first}; ++n; }
    int top() const { if (empty()) throw std::out_of_range("empty"); return first->value; }
    void pop() {
        if (empty()) throw std::out_of_range("empty");
        Node* p = first;
        first = first->next;
        delete p;
        --n;
    }
    void clear() { while (!empty()) pop(); }
};

int main() {
    StackFixed a;
    StackDynamicArray b;
    StackVector c;
    StackLinked d;
    for (int i = 1; i <= 5; ++i) {
        a.push(i); b.push(i); c.push(i); d.push(i);
    }
    while (!a.empty()) {
        int x = a.top();
        assert(b.top() == x && c.top() == x && d.top() == x);
        std::cout << x << ' ';
        a.pop(); b.pop(); c.pop(); d.pop();
    }
    std::cout << '\n';
}
