#include <stdexcept>
#include <climits>
#include <utility>
#include <stdlib.h>

// 1. Стек на фиксированном массиве.
class StackFixed {
private:
    int a[5];
    int n;

public:
    StackFixed();
    int size() const;
    bool empty() const;
    void clear();
    void push(int x);
    int top() const;
    void pop();
};

void StackFixed::push(int x) {
    if (n < 5) {
        a[n] = x;
        n++;
    }
}

// 2. Стек на динамическом массиве.
class StackDynamicArray {
private:
    int* a;
    int n;
    int cap;

public:
    StackDynamicArray();
    ~StackDynamicArray();
    StackDynamicArray(const StackDynamicArray& other);
    StackDynamicArray& operator=(const StackDynamicArray& other);

    int size() const;
    int capacity() const;
    bool empty() const;
    void clear();
    void push(int x);
    int top() const;
    void pop();
};

void StackDynamicArray::push(int x) {
    if (n == cap) {
        int newCap = 2 * cap + 1;
        int* b = new int[newCap];

        for (int i = 0; i < n; i++)
            b[i] = a[i];

        delete[] a;
        a = b;
        cap = newCap;
    }

    a[n] = x;
    n++;
}

// 3. Стек на собственном векторе.

class VectorInt {
private:
    int* v;
    int n;
    int cap;

public:
    explicit VectorInt(int count = 0);
    ~VectorInt();
    VectorInt(const VectorInt& other);
    VectorInt& operator=(const VectorInt& other);

    int size() const;
    int capacity() const;
    bool empty() const;
    void clear();
    int& at(int i);
    const int& at(int i) const;
    int back() const;
    void push_back(int x);
    void pop_back();
};

class StackVector {
private:
    VectorInt data;
public:
    bool empty() const;
    int size() const;
    void clear();
    void push(int x);
    int top() const;
    void pop();
};

inline void StackVector::push(int x) {
    data.push_back(x);
}

// 4. Стек на односвязном списке.

typedef struct StackNode {
    int value;
    struct StackNode* next;
} StackNode;

typedef struct {
    StackNode* top;
    int size;
} ListStack;

int push_list(ListStack* stack, int value) {
    StackNode* new_node =
        (StackNode*)malloc(sizeof(StackNode));

    if (new_node == NULL) {
        return -1;
    }

    new_node->value = value;
    new_node->next = stack->top;
    stack->top = new_node;
    stack->size++;

    return 0;
}

int main() {}
