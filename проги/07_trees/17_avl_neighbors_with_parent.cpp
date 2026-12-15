#include <iostream>
#include <cassert>
#include <stdexcept>
#include <algorithm>

class AVLTree {
public:
    struct Node {
        int key, height;
        Node *left, *right, *parent;
        Node(int x) : key(x), height(1),
                      left(nullptr), right(nullptr), parent(nullptr) {}
    };
private:
    Node* root = nullptr;

    Node* findNode(int key) const;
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
    if (a->left != nullptr) a->left->parent = a;
    b->parent = a->parent;
    b->right = a;
    a->parent = b;
    update(a);
    update(b);
    return b;
}

AVLTree::Node* AVLTree::rotateLeft(Node* a) {
    Node* b = a->right;
    a->right = b->left;
    if (a->right != nullptr) a->right->parent = a;
    b->parent = a->parent;
    b->left = a;
    a->parent = b;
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

    if (key < p->key) {
        p->left = insertRec(p->left, key);
        p->left->parent = p;
    }
    else if (key > p->key) {
        p->right = insertRec(p->right, key);
        p->right->parent = p;
    }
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
            if (q != nullptr) q->parent = p->parent;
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

// The parent-pointer version from ticket 17.
AVLTree::Node* findMin(AVLTree::Node* p) {
    if (p == nullptr)
        return nullptr;

    while (p->left != nullptr)
        p = p->left;

    return p;
}

AVLTree::Node* findMax(AVLTree::Node* p) {
    if (p == nullptr)
        return nullptr;

    while (p->right != nullptr)
        p = p->right;

    return p;
}

AVLTree::Node* findSuccessor(AVLTree::Node* p) {
    if (p == nullptr)
        return nullptr;

    if (p->right != nullptr)
        return findMin(p->right);

    AVLTree::Node* q = p->parent;

    while (q != nullptr &&
           p == q->right) {
        p = q;
        q = q->parent;
    }

    return q;
}

AVLTree::Node* findPredecessor(AVLTree::Node* p) {
    if (p == nullptr)
        return nullptr;

    if (p->left != nullptr)
        return findMax(p->left);

    AVLTree::Node* parent = p->parent;

    while (parent != nullptr &&
           p == parent->left) {
        p = parent;
        parent = parent->parent;
    }

    return parent;
}

AVLTree::Node* AVLTree::findNode(int key) const {
    Node* p = root;
    while (p != nullptr && p->key != key)
        p = key < p->key ? p->left : p->right;
    return p;
}
const AVLTree::Node* AVLTree::minimum() const { return findMin(root); }
const AVLTree::Node* AVLTree::maximum() const { return findMax(root); }
const AVLTree::Node* AVLTree::next(int key) const { return findSuccessor(findNode(key)); }
const AVLTree::Node* AVLTree::prev(int key) const { return findPredecessor(findNode(key)); }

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
