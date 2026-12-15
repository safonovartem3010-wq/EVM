#include <iostream>
#include <cassert>
#include <stdexcept>
#include <algorithm>

class AVLTree {
public:
    struct Node {
        int key, height;
        Node *left, *right;
        Node(int x) : key(x), height(1),
                      left(nullptr), right(nullptr) {}
    };
private:
    Node* root = nullptr;

    int height(const Node* p) const;
    int balance(const Node* p) const;
    void update(Node* p);
    Node* rotateRight(Node* p);
    Node* rotateLeft(Node* p);
    Node* fix(Node* p);
    Node* insertRec(Node* p, int key);
    Node* eraseRec(Node* p, int key);
    void clear(Node* p);

public:
    AVLTree() = default;
    ~AVLTree() { clear(root); }
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
    const Node* minimum() const;
    const Node* maximum() const;
    const Node* next(int key) const;
    const Node* prev(int key) const;
    bool contains(int key) const;
    void insert(int key);
    void erase(int key);
};

int AVLTree::height(const Node* p) const {
    if (p == nullptr) return 0;
    return p->height;
}

int AVLTree::balance(const Node* p) const {
    return height(p->left) - height(p->right);
}

void AVLTree::update(Node* p) {
    p->height = 1 + std::max(height(p->left), height(p->right));
}

bool AVLTree::contains(int key) const {
    const Node* p = root;
    while (p != nullptr) {
        if (key == p->key) return true;
        if (key < p->key) p = p->left;
        else p = p->right;
    }
    return false;
}

AVLTree::Node* AVLTree::rotateRight(Node* a) {
    Node* b = a->left;
    a->left = b->right;
    b->right = a;
    update(a);
    update(b);
    return b;
}

AVLTree::Node* AVLTree::rotateLeft(Node* a) {
    Node* b = a->right;
    a->right = b->left;
    b->left = a;
    update(a);
    update(b);
    return b;
}

AVLTree::Node* AVLTree::fix(Node* p) {
    update(p);
    if (balance(p) == 2) {
        if (balance(p->left) < 0)
            p->left = rotateLeft(p->left);
        return rotateRight(p);
    }
    if (balance(p) == -2) {
        if (balance(p->right) > 0)
            p->right = rotateRight(p->right);
        return rotateLeft(p);
    }
    return p;
}

AVLTree::Node* AVLTree::insertRec(Node* p, int key) {
    if (p == nullptr) return new Node(key);

    if (key < p->key)
        p->left = insertRec(p->left, key);
    else if (key > p->key)
        p->right = insertRec(p->right, key);
    else return p;

    return fix(p);
}

void AVLTree::insert(int key) {
    root = insertRec(root, key);
}

AVLTree::Node* AVLTree::eraseRec(Node* p, int key) {
    if (p == nullptr) return nullptr;

    if (key < p->key)
        p->left = eraseRec(p->left, key);
    else if (key > p->key)
        p->right = eraseRec(p->right, key);
    else {
        if (p->left == nullptr || p->right == nullptr) {
            Node* q = p->left;
            if (q == nullptr) q = p->right;
            delete p;
            return q;
        }
        Node* q = p->right;
        while (q->left != nullptr) q = q->left;
        p->key = q->key;
        p->right = eraseRec(p->right, p->key);
    }
    return fix(p);
}

void AVLTree::erase(int key) {
    root = eraseRec(root, key);
}

void AVLTree::clear(Node* p) {
    if (p == nullptr) return;
    clear(p->left);
    clear(p->right);
    delete p;
}

const AVLTree::Node* AVLTree::minimum() const {
    const Node* p = root;
    while (p != nullptr && p->left != nullptr) p = p->left;
    return p;
}
const AVLTree::Node* AVLTree::maximum() const {
    const Node* p = root;
    while (p != nullptr && p->right != nullptr) p = p->right;
    return p;
}

// Unlike ticket 17's parent-pointer variant, search from the root.
// Return the next greater / previous smaller key, even if key is absent.
const AVLTree::Node* AVLTree::next(int key) const {
    const Node* p = root;
    const Node* q = nullptr;
    while (p != nullptr) {
        if (p->key > key) { q = p; p = p->left; }
        else p = p->right;
    }
    return q;
}
const AVLTree::Node* AVLTree::prev(int key) const {
    const Node* p = root;
    const Node* q = nullptr;
    while (p != nullptr) {
        if (p->key < key) { q = p; p = p->right; }
        else p = p->left;
    }
    return q;
}

int main() {
    AVLTree t;
    for (int x : {8, 3, 10, 1, 6, 14, 4, 7, 13}) t.insert(x);
    std::cout << "Search 6: " << t.contains(6) << '\n';
    std::cout << "Min: " << t.minimum()->key << '\n';
    std::cout << "Max: " << t.maximum()->key << '\n';
    std::cout << "Next of 6: " << t.next(6)->key << '\n';
    std::cout << "Prev of 6: " << t.prev(6)->key << '\n';
    t.erase(8); t.erase(1); t.erase(14);
    assert(!t.contains(8) && !t.contains(1) && !t.contains(14));
    for (const AVLTree::Node* p = t.minimum(); p != nullptr; p = t.next(p->key))
        std::cout << p->key << ' ';
    std::cout << '\n';
}
