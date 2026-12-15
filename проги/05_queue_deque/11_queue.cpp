#include <iostream>
#include <cassert>
#include <stdexcept>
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

QueueShift::QueueShift() : n(0) {}
bool QueueShift::empty() const { return n == 0; }
int QueueShift::size() const { return n; }
void QueueShift::clear() { n = 0; }
void QueueShift::push(int x) { if (n == C) throw std::overflow_error("full"); a[n++] = x; }
int QueueShift::front() const { if (empty()) throw std::out_of_range("empty"); return a[0]; }
void QueueShift::pop()
{
    if (n == 0)
        throw std::out_of_range("empty queue");
    for (int i = 1; i < n; ++i)
        a[i - 1] = a[i];
    --n;
}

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

QueueLinear::QueueLinear() : head(0), tail(0) {}
bool QueueLinear::empty() const { return head == tail; }
int QueueLinear::size() const { return tail - head; }
void QueueLinear::clear() { head = tail = 0; }
int QueueLinear::front() const { if (empty()) throw std::out_of_range("empty"); return a[head]; }
void QueueLinear::pop() { if (empty()) throw std::out_of_range("empty"); ++head; }
void QueueLinear::push(int x)
{
    if (tail == C)
        throw std::overflow_error("end of array");
    a[tail] = x;
    ++tail;
}

#include <stdexcept>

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

int QueueFixed::size() const { return n; }
bool QueueFixed::empty() const { return n == 0; }
bool QueueFixed::filled() const { return n == C; }
void QueueFixed::clear() { head = n = 0; }
int QueueFixed::front() const { if (empty()) throw std::out_of_range("empty"); return a[head]; }
int QueueFixed::back() const { if (empty()) throw std::out_of_range("empty"); return a[(head + n - 1) % C]; }
void QueueFixed::pop() {
    if (empty()) throw std::out_of_range("empty");
    head = (head + 1) % C;
    --n;
}
void QueueFixed::push(int x) {
    if (n == C) {
        throw std::overflow_error("queue is full");
    }
    int pos = (head + n) % C;
    a[pos] = x;
    ++n;
}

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

QueueLinked::~QueueLinked() { clear(); }
int QueueLinked::size() const { return n; }
bool QueueLinked::empty() const { return first == nullptr; }
void QueueLinked::clear() { while (!empty()) pop(); }
int QueueLinked::front() const { if (empty()) throw std::out_of_range("empty"); return first->value; }
int QueueLinked::back() const { if (empty()) throw std::out_of_range("empty"); return last->value; }
void QueueLinked::pop() {
    if (empty()) throw std::out_of_range("empty");
    Node* p = first;
    first = first->next;
    if (first == nullptr) last = nullptr;
    delete p;
    --n;
}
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

int main() {
    QueueShift a;
    QueueLinear b;
    QueueFixed c;
    QueueLinked d;
    for (int i = 1; i <= 5; ++i) { a.push(i); b.push(i); c.push(i); d.push(i); }
    while (!a.empty()) {
        int x = a.front();
        assert(b.front() == x && c.front() == x && d.front() == x);
        std::cout << x << ' ';
        a.pop(); b.pop(); c.pop(); d.pop();
    }
    c.push(10); d.push(10);
    assert(c.front() == 10 && d.back() == 10);
    std::cout << '\n';
}
