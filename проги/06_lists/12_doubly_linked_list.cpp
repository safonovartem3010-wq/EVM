#include <iostream>
#include <cassert>
#include <stdexcept>
#include <cstddef>

struct L2Node {
    int value;
    L2Node* prev;
    L2Node* next;
};

struct L2List {
    L2Node* first = nullptr;
    L2Node* last = nullptr;
    L2Node* cur = nullptr;
    std::size_t n = 0;

    L2List() = default;
    L2List(const L2List&) = delete;
    L2List& operator=(const L2List&) = delete;
    ~L2List();

    void insert_after(int x);
};

void L2List::insert_after(int x) {
    L2Node* p = new L2Node{x, nullptr, nullptr};

    if (cur == nullptr) {
        first = last = cur = p;
    }
    else {
        p->prev = cur;
        p->next = cur->next;

        if (cur->next != nullptr) {
            cur->next->prev = p;
        }
        else {
            last = p;
        }

        cur->next = p;
        cur = p;
    }

    ++n;
}

L2List::~L2List() {
    while (first != nullptr) {
        L2Node* p = first;
        first = first->next;
        delete p;
    }
}

bool erase_current(L2List& l) {
    L2Node* p = l.cur;
    if (p == nullptr) return false;
    if (p->prev != nullptr) p->prev->next = p->next;
    else l.first = p->next;
    if (p->next != nullptr) p->next->prev = p->prev;
    else l.last = p->prev;
    l.cur = p->next != nullptr ? p->next : p->prev;
    delete p;
    --l.n;
    return true;
}

int main() {
    L2List l;
    l.insert_after(1); l.insert_after(2); l.insert_after(3);
    l.cur = l.first->next;
    erase_current(l);
    for (L2Node* p = l.first; p != nullptr; p = p->next)
        std::cout << p->value << ' ';
    std::cout << '\n';
}
