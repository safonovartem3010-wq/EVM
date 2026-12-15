#include <iostream>
#include <cassert>
#include <stdexcept>
#include <cstddef>

struct L1Node {
    int value;
    L1Node* next;
};

struct L1List {
    L1Node sentinel{0, nullptr};
    L1Node* cur = &sentinel;
    std::size_t n = 0;

    L1List() = default;
    L1List(const L1List&) = delete;
    L1List& operator=(const L1List&) = delete;
    ~L1List();

    void insert_after(int x);
};

void L1List::insert_after(int x) {
    L1Node* p = new L1Node{x, cur->next};
    cur->next = p;
    ++n;
}

L1List::~L1List() {
    while (sentinel.next != nullptr) {
        L1Node* p = sentinel.next;
        sentinel.next = p->next;
        delete p;
    }
}

bool erase_after(L1List& l) {
    L1Node* p = l.cur->next;
    if (p == nullptr) return false;
    l.cur->next = p->next;
    delete p;
    --l.n;
    return true;
}

int main() {
    L1List l;
    l.insert_after(1);
    l.cur = l.cur->next;
    l.insert_after(2);
    l.insert_after(3);
    erase_after(l);
    for (L1Node* p = l.sentinel.next; p != nullptr; p = p->next)
        std::cout << p->value << ' ';
    std::cout << '\n';
}
