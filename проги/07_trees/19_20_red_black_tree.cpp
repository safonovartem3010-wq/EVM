#include <iostream>
#include <cassert>

// A shared black fictitious leaf replaces nullptr.
class RBTree {
public:
    struct Node {
        int key;
        bool red;
        Node *parent, *left, *right;
    };
private:
    Node* nil;
    Node* root;

    Node* find(int key) const {
        Node* p = root;
        while (p != nil && p->key != key)
            p = key < p->key ? p->left : p->right;
        return p;
    }
    Node* minNode(Node* p) const {
        while (p != nil && p->left != nil) p = p->left;
        return p;
    }
    Node* maxNode(Node* p) const {
        while (p != nil && p->right != nil) p = p->right;
        return p;
    }
    void rotateLeft(Node* a) {
        Node* b = a->right;
        a->right = b->left;
        if (b->left != nil) b->left->parent = a;
        b->parent = a->parent;
        if (a->parent == nil) root = b;
        else if (a == a->parent->left) a->parent->left = b;
        else a->parent->right = b;
        b->left = a;
        a->parent = b;
    }
    void rotateRight(Node* a) {
        Node* b = a->left;
        a->left = b->right;
        if (b->right != nil) b->right->parent = a;
        b->parent = a->parent;
        if (a->parent == nil) root = b;
        else if (a == a->parent->left) a->parent->left = b;
        else a->parent->right = b;
        b->right = a;
        a->parent = b;
    }
    void fixInsert(Node* x) {
        while (x->parent->red) {
            Node* p = x->parent;
            Node* g = p->parent;
            if (p == g->left) {
                Node* u = g->right;
                if (u->red) {
                    p->red = u->red = false;
                    g->red = true;
                    x = g;
                } else {
                    if (x == p->right) { x = p; rotateLeft(x); }
                    x->parent->red = false;
                    x->parent->parent->red = true;
                    rotateRight(x->parent->parent);
                }
            } else {
                Node* u = g->left;
                if (u->red) {
                    p->red = u->red = false;
                    g->red = true;
                    x = g;
                } else {
                    if (x == p->left) { x = p; rotateRight(x); }
                    x->parent->red = false;
                    x->parent->parent->red = true;
                    rotateLeft(x->parent->parent);
                }
            }
        }
        root->red = false;
    }
    void replaceNode(Node* p, Node* q) {
        if (p->parent == nil) root = q;
        else if (p == p->parent->left) p->parent->left = q;
        else p->parent->right = q;
        q->parent = p->parent;
    }
    void fixErase(Node* x) {
        while (x != root && !x->red) {
            Node* p = x->parent;
            if (x == p->left) {
                Node* b = p->right;
                // 1. Red brother.
                if (b->red) {
                    b->red = false; p->red = true;
                    rotateLeft(p); b = p->right;
                }
                // 2. Black brother with two black children.
                if (!b->left->red && !b->right->red) {
                    b->red = true;
                    x = p;
                } else {
                    // 3. Near child red, far child black.
                    if (!b->right->red) {
                        b->left->red = false; b->red = true;
                        rotateRight(b); b = p->right;
                    }
                    // 4. Far child red.
                    b->red = p->red;
                    p->red = false; b->right->red = false;
                    rotateLeft(p); x = root;
                }
            } else {
                Node* b = p->left;
                if (b->red) {
                    b->red = false; p->red = true;
                    rotateRight(p); b = p->left;
                }
                if (!b->right->red && !b->left->red) {
                    b->red = true;
                    x = p;
                } else {
                    if (!b->left->red) {
                        b->right->red = false; b->red = true;
                        rotateLeft(b); b = p->left;
                    }
                    b->red = p->red;
                    p->red = false; b->left->red = false;
                    rotateRight(p); x = root;
                }
            }
        }
        x->red = false;
    }
    void destroy(Node* p) {
        if (p == nil) return;
        destroy(p->left); destroy(p->right); delete p;
    }
public:
    RBTree() {
        nil = new Node{0, false, nullptr, nullptr, nullptr};
        nil->parent = nil->left = nil->right = nil;
        root = nil;
    }
    ~RBTree() { destroy(root); delete nil; }
    RBTree(const RBTree&) = delete;
    RBTree& operator=(const RBTree&) = delete;
    bool contains(int x) const { return find(x) != nil; }
    bool insert(int key) {
        Node* p = root;
        Node* q = nil;
        while (p != nil) {
            q = p;
            if (key == p->key) return false;
            p = key < p->key ? p->left : p->right;
        }
        Node* x = new Node{key, true, q, nil, nil};
        if (q == nil) root = x;
        else if (key < q->key) q->left = x;
        else q->right = x;
        fixInsert(x);
        return true;
    }
    bool erase(int key) {
        Node* p = find(key);
        if (p == nil) return false;
        if (p->left != nil && p->right != nil) {
            Node* q = minNode(p->right);
            p->key = q->key;
            p = q;
        }
        bool red = p->red;
        Node* x = p->left != nil ? p->left : p->right;
        replaceNode(p, x);
        delete p;
        if (!red) fixErase(x);
        return true;
    }
    const Node* minimum() const {
        Node* p = minNode(root);
        return p == nil ? nullptr : p;
    }
    const Node* maximum() const {
        Node* p = maxNode(root);
        return p == nil ? nullptr : p;
    }
    const Node* next(int key) const {
        Node* p = root;
        Node* q = nil;
        while (p != nil) {
            if (key < p->key) { q = p; p = p->left; }
            else p = p->right;
        }
        return q == nil ? nullptr : q;
    }
    const Node* prev(int key) const {
        Node* p = root;
        Node* q = nil;
        while (p != nil) {
            if (p->key < key) { q = p; p = p->right; }
            else p = p->left;
        }
        return q == nil ? nullptr : q;
    }
};

int main() {
    RBTree t;
    for (int x : {8, 3, 10, 1, 6, 14, 4, 7, 13}) t.insert(x);
    std::cout << "Search 6: " << t.contains(6) << '\n';
    std::cout << "Min: " << t.minimum()->key << '\n';
    std::cout << "Max: " << t.maximum()->key << '\n';
    std::cout << "Next of 6: " << t.next(6)->key << '\n';
    std::cout << "Prev of 6: " << t.prev(6)->key << '\n';
    t.erase(8); t.erase(1); t.erase(14);
    assert(!t.contains(8) && !t.contains(1) && !t.contains(14));
    for (const RBTree::Node* p = t.minimum(); p != nullptr; p = t.next(p->key))
        std::cout << p->key << ' ';
    std::cout << '\n';
}
