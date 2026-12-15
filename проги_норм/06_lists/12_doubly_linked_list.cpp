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

int main() {}
