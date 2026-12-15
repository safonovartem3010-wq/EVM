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

int main() {}
