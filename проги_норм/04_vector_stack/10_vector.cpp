#include <stdexcept>
#include <climits>
#include <utility>

// 1. Вектор фиксированной вместимости.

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

void VectorFixed::push_back(int x) {
    if (n < 5) {
        a[n] = x;
        n++;
    }
}

// 2. Динамический вектор.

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

int main() {}
