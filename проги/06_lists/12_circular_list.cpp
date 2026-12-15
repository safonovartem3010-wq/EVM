#include <iostream>
#include <cassert>
#include <stdexcept>
#include <cstddef>

struct CNode {
    int value;
    CNode* next;
};

struct CList {
    CNode* cur = nullptr;
    std::size_t n = 0;

    CList() = default;
    CList(const CList&) = delete;
    CList& operator=(const CList&) = delete;
    ~CList();

    void insert_after(int x);
};

void CList::insert_after(int x) {
    if (cur == nullptr) {
        CNode* p = new CNode{x, nullptr};
        p->next = p;
        cur = p;
    }
    else {
        CNode* p = new CNode{x, cur->next};
        cur->next = p;
    }
    ++n;
}

CList::~CList() {
    if (cur == nullptr) return;
    CNode* p = cur->next;
    while (p != cur) {
        CNode* q = p;
        p = p->next;
        delete q;
    }
    delete cur;
}

bool erase_after(CList& l) {
    if (l.cur == nullptr) return false;
    CNode* p = l.cur->next;
    if (p == l.cur) l.cur = nullptr;
    else l.cur->next = p->next;
    delete p;
    --l.n;
    return true;
}

int main() {
    CList l;
    l.insert_after(1); l.insert_after(3); l.insert_after(2);
    CNode* p = l.cur;
    if (p != nullptr) {
        do { std::cout << p->value << ' '; p = p->next; } while (p != l.cur);
    }
    std::cout << '\n';
    erase_after(l);
}
