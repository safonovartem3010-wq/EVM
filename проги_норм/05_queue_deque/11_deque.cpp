#include <stdexcept>

// 1. Дек на кольцевом массиве.
class DequeFixed {
private:
    static const int C = 5;
    int a[C];
    int head;
    int n;
public:
    DequeFixed();
    bool empty() const;
    bool filled() const;
    int size() const;
    void clear();
    void push_front(int x);
    void push_back(int x);
    int front() const;
    int back() const;
    void pop_front();
    void pop_back();
};

void DequeFixed::push_front(int x)
{
    if (n == C)
        throw std::overflow_error("deque is full");
    head = (head == 0) ? C - 1 : head - 1;
    a[head] = x;
    ++n;
}

// 2. Дек на двусвязном списке.
class DequeLinked {
private:
    struct Node {
        int value;
        Node* prev;
        Node* next;
    };
    Node* first;
    Node* last;
    int n;
public:
    DequeLinked();
    ~DequeLinked();
    DequeLinked(const DequeLinked&) = delete;
    DequeLinked& operator=(const DequeLinked&) = delete;
    bool empty() const;
    int size() const;
    void clear();
    void push_front(int x);
    void push_back(int x);
    int front() const;
    int back() const;
    void pop_front();
    void pop_back();
};

void DequeLinked::pop_back()
{
    if (last == nullptr)
        throw std::out_of_range("empty deque");
    Node* old = last;
    last = old->prev;
    if (last != nullptr)
        last->next = nullptr;
    else
        first = nullptr;
    delete old;
    --n;
}

int main() {}
