#include <stdexcept>

// 1. Очередь со сдвигом элементов.
class QueueShift {
private:
    static const int C = 6;
    int a[C];
    int n;
public:
    QueueShift();
    bool empty() const;
    int size() const;
    void clear();
    void push(int x);
    int front() const;
    void pop();
};

void QueueShift::pop()
{
    if (n == 0)
        throw std::out_of_range("empty queue");
    for (int i = 1; i < n; ++i)
        a[i - 1] = a[i];
    --n;
}

// 2. Очередь без сдвига элементов.
class QueueLinear {
private:
    static const int C = 6;
    int a[C];
    int head;
    int tail;
public:
    QueueLinear();
    bool empty() const;
    int size() const;
    void clear();
    void push(int x);
    int front() const;
    void pop();
};

void QueueLinear::push(int x)
{
    if (tail == C)
        throw std::overflow_error("end of array");
    a[tail] = x;
    ++tail;
}

// 3. Очередь на кольцевом массиве.

class QueueFixed {
private:
    static const int C = 5;
    int a[C];
    int head;
    int n;
public:
    QueueFixed() : head(0), n(0) {}
    int size() const;
    bool empty() const;
    bool filled() const;
    void clear();
    void push(int x);
    int front() const;
    int back() const;
    void pop();
};

void QueueFixed::push(int x) {
    if (n == C) {
        throw std::overflow_error("queue is full");
    }
    int pos = (head + n) % C;
    a[pos] = x;
    ++n;
}

// 4. Очередь на односвязном списке.
class QueueLinked {
private:
    struct Node {
        int value;
        Node* next;
    };

    Node* first;
    Node* last;
    int n;

public:
    QueueLinked() : first(nullptr),
                    last(nullptr), n(0) {}
    ~QueueLinked();

    QueueLinked(const QueueLinked&) = delete;
    QueueLinked& operator=(const QueueLinked&) = delete;

    bool empty() const;
    int size() const;
    void clear();
    void push(int x);
    int front() const;
    int back() const;
    void pop();
};

void QueueLinked::push(int x) {
    Node* p = new Node{x, nullptr};

    if (last == nullptr) {
        first = last = p;
    }
    else {
        last->next = p;
        last = p;
    }

    ++n;
}

int main() {}
