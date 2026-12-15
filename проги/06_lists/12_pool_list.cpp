#include <iostream>
#include <cassert>
#include <stdexcept>
struct PoolNode {
    int value;
    int next;
};

struct PoolL1 {
    PoolNode* f;
    int cap;
    int cur;
    int n;

    PoolL1() : f(new PoolNode[4]{}),
               cap(4), cur(1), n(0) {
        f[0].next = 2;
        f[1].next = 0;
        f[2].next = 3;
        f[3].next = 0;
    }

    ~PoolL1();
    PoolL1(const PoolL1&) = delete;
    PoolL1& operator=(const PoolL1&) = delete;
    void insert_after(int x);
};

void PoolL1::insert_after(int x) {
    if (f[0].next == 0) {
        int old = cap;
        PoolNode* b = new PoolNode[2 * old]{};
        for (int i = 0; i < old; ++i)
            b[i] = f[i];
        for (int i = old; i < 2 * old - 1; ++i)
            b[i].next = i + 1;
        b[2 * old - 1].next = 0;
        delete[] f;
        f = b;
        cap = 2 * old;
        f[0].next = old;
    }

    int p = f[0].next;
    f[0].next = f[p].next;
    f[p].value = x;
    f[p].next = f[cur].next;
    f[cur].next = p;
    ++n;
}

PoolL1::~PoolL1() { delete[] f; }

bool erase_after(PoolL1& l) {
    int p = l.f[l.cur].next;
    if (p == 0) return false;
    l.f[l.cur].next = l.f[p].next;
    l.f[p].next = l.f[0].next;
    l.f[0].next = p;
    --l.n;
    return true;
}

int main() {
    PoolL1 l;
    for (int i = 1; i <= 10; ++i) l.insert_after(i);
    erase_after(l);
    for (int p = l.f[1].next; p != 0; p = l.f[p].next)
        std::cout << l.f[p].value << ' ';
    std::cout << '\n';
}
