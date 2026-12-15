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

int main() {}
