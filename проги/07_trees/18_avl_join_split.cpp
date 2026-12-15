#include <iostream>
#include <algorithm>
#include <cassert>

struct Node {
    int key, height;
    Node *left, *right;
    Node(int x) : key(x), height(1), left(nullptr), right(nullptr) {}
};

int height(const Node* p) { return p == nullptr ? 0 : p->height; }
int balance(const Node* p) { return height(p->left) - height(p->right); }
void update(Node* p) { p->height = 1 + std::max(height(p->left), height(p->right)); }
Node* rotateRight(Node* a) {
    Node* b = a->left;
    a->left = b->right;
    b->right = a;
    update(a); update(b);
    return b;
}
Node* rotateLeft(Node* a) {
    Node* b = a->right;
    a->right = b->left;
    b->left = a;
    update(a); update(b);
    return b;
}
Node* fix(Node* p) {
    update(p);
    if (balance(p) == 2) {
        if (balance(p->left) < 0) p->left = rotateLeft(p->left);
        return rotateRight(p);
    }
    if (balance(p) == -2) {
        if (balance(p->right) > 0) p->right = rotateRight(p->right);
        return rotateLeft(p);
    }
    return p;
}
Node* insert(Node* p, int x) {
    if (p == nullptr) return new Node(x);
    if (x < p->key) p->left = insert(p->left, x);
    else if (x > p->key) p->right = insert(p->right, x);
    else return p;
    return fix(p);
}

// All keys in L < x->key < all keys in R. Reuses node x.
Node* Join(Node* L, Node* x, Node* R) {
    if (height(L) > height(R) + 1) {
        L->right = Join(L->right, x, R);
        return fix(L);
    }
    if (height(R) > height(L) + 1) {
        R->left = Join(L, x, R->left);
        return fix(R);
    }
    x->left = L;
    x->right = R;
    update(x);
    return x;
}

Node* extractMax(Node* p, Node*& x) {
    if (p->right == nullptr) {
        x = p;
        Node* q = p->left;
        x->left = nullptr;
        return q;
    }
    p->right = extractMax(p->right, x);
    return fix(p);
}

// All keys in L < all keys in R.
Node* Merge(Node* L, Node* R) {
    if (L == nullptr) return R;
    if (R == nullptr) return L;
    Node* x = nullptr;
    L = extractMax(L, x);
    return Join(L, x, R);
}

// Consumes p. L contains keys < x, R contains keys > x.
// If key x exists, return its node separately in E.
void Split(Node* p, int x, Node*& L, Node*& E, Node*& R) {
    if (p == nullptr) { L = E = R = nullptr; return; }
    Node* a = p->left;
    Node* b = p->right;
    p->left = p->right = nullptr;
    p->height = 1;
    if (p->key == x) { L = a; E = p; R = b; }
    else if (p->key < x) {
        Node* q;
        Split(b, x, q, E, R);
        L = Join(a, p, q);
    }
    else {
        Node* q;
        Split(a, x, L, E, q);
        R = Join(q, p, b);
    }
}

void print(Node* p) {
    if (p == nullptr) return;
    print(p->left); std::cout << p->key << ' '; print(p->right);
}
void clear(Node* p) {
    if (p == nullptr) return;
    clear(p->left); clear(p->right); delete p;
}

int main() {
    Node* t = nullptr;
    for (int i = 1; i <= 15; ++i) t = insert(t, i);
    Node *L, *E, *R;
    Split(t, 8, L, E, R);
    print(L); std::cout << '\n';
    print(R); std::cout << '\n';
    assert(E != nullptr && E->key == 8);
    t = Join(L, E, R);
    print(t); std::cout << '\n';
    Split(t, 8, L, E, R);
    delete E;
    t = Merge(L, R);
    clear(t);
}
