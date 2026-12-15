#include <iostream>
#include <cassert>
#include <stdexcept>
#include <stdexcept>

class VectorFixed {
private:
    int a[5];
    int n;

public:
    explicit VectorFixed(int count = 0);
    int size() const;
    int capacity() const;
    bool empty() const;
    void clear();
    void push_back(int x);
    int back() const;
    void pop_back();
    int& at(int i);
    const int& at(int i) const;
};

VectorFixed::VectorFixed(int count) : n(count) {
    if (count < 0 || count > 5) throw std::length_error("size");
    for (int i = 0; i < n; ++i) a[i] = 0;
}
int VectorFixed::size() const { return n; }
int VectorFixed::capacity() const { return 5; }
bool VectorFixed::empty() const { return n == 0; }
void VectorFixed::clear() { n = 0; }
void VectorFixed::push_back(int x) {
    if (n == 5) throw std::overflow_error("full vector");
    a[n++] = x;
}
int VectorFixed::back() const { return at(n - 1); }
void VectorFixed::pop_back() { if (n == 0) throw std::out_of_range("empty"); --n; }
int& VectorFixed::at(int i) {
    if (i < 0 || i >= n) throw std::out_of_range("index");
    return a[i];
}
const int& VectorFixed::at(int i) const {
    if (i < 0 || i >= n) throw std::out_of_range("index");
    return a[i];
}

#include <stdexcept>
#include <climits>
#include <utility>

class VectorInt {
private:
    int* v;
    int n;
    int cap;

public:
    explicit VectorInt(int count = 0);
    ~VectorInt();
    VectorInt(const VectorInt& other);
    VectorInt& operator=(const VectorInt& other);

    int size() const;
    int capacity() const;
    bool empty() const;
    void clear();
    int& at(int i);
    const int& at(int i) const;
    int back() const;
    void push_back(int x);
    void pop_back();
};

VectorInt::VectorInt(int count) : v(nullptr), n(count), cap(count) {
    if (count < 0) throw std::length_error("size");
    v = new int[cap]{};
}
VectorInt::~VectorInt() { delete[] v; }
VectorInt::VectorInt(const VectorInt& other)
    : v(new int[other.cap]), n(other.n), cap(other.cap) {
    for (int i = 0; i < n; ++i) v[i] = other.v[i];
}
VectorInt& VectorInt::operator=(const VectorInt& other) {
    if (this != &other) {
        VectorInt tmp(other);
        std::swap(v, tmp.v);
        std::swap(n, tmp.n);
        std::swap(cap, tmp.cap);
    }
    return *this;
}
int VectorInt::size() const { return n; }
int VectorInt::capacity() const { return cap; }
bool VectorInt::empty() const { return n == 0; }
void VectorInt::clear() { n = 0; }
int& VectorInt::at(int i) {
    if (i < 0 || i >= n) throw std::out_of_range("index");
    return v[i];
}
const int& VectorInt::at(int i) const {
    if (i < 0 || i >= n) throw std::out_of_range("index");
    return v[i];
}
int VectorInt::back() const { return at(n - 1); }
void VectorInt::pop_back() { if (n == 0) throw std::out_of_range("empty"); --n; }

void VectorInt::push_back(int x)
{
    if (n == cap) {
        if (cap > (INT_MAX - 1) / 2)
            throw std::length_error("too large");

        int newCap = 2 * cap + 1;
        int* w = new int[newCap];
        for (int i = 0; i < n; ++i)
            w[i] = v[i];

        delete[] v;
        v = w;
        cap = newCap;
    }
    v[n] = x;
    ++n;
}

int main() {
    VectorFixed f;
    f.push_back(3); f.push_back(5);
    assert(f.back() == 5);
    f.pop_back();
    assert(f.at(0) == 3);

    VectorInt v;
    for (int i = 0; i < 10; ++i) v.push_back(i);
    VectorInt w = v;
    w.at(0) = 100;
    assert(v.at(0) == 0 && w.at(0) == 100);
    v.pop_back();
    for (int i = 0; i < v.size(); ++i) std::cout << v.at(i) << ' ';
    std::cout << '\n';
}
