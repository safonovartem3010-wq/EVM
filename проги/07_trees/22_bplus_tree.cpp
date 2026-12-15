#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

// Minimum degree t = 2. Split after overflow (ticket 22).
// Internal separators are minimum keys of their right subtrees.
class BPlusTree {
    struct Node {
        bool leaf;
        std::vector<int> key;
        std::vector<Node*> child;
        Node* next = nullptr;
        int first = 0; // Minimum key in this subtree.
        explicit Node(bool isLeaf) : leaf(isLeaf) {}
    };
    Node* root = nullptr;
    int t = 2;

    int childIndex(Node* p, int x) const {
        int i = 0;
        while (i < (int)p->key.size() && x >= p->key[i]) ++i;
        return i;
    }
    // Restore separators from the cached minima of children.
    void update(Node* p) {
        if (p->leaf) {
            if (!p->key.empty()) p->first = p->key[0];
        } else {
            p->first = p->child[0]->first;
            p->key.clear();
            for (int i = 1; i < (int)p->child.size(); ++i)
                p->key.push_back(p->child[i]->first);
        }
    }
    // Returns a new right node after a split, otherwise nullptr.
    Node* insertRec(Node* p, int x, int& middle) {
        if (p->leaf) {
            auto it = std::lower_bound(p->key.begin(), p->key.end(), x);
            p->key.insert(it, x);
            update(p);
            if ((int)p->key.size() < 2*t) return nullptr;
            Node* q = new Node(true);
            q->key.assign(p->key.begin() + t, p->key.end());
            p->key.resize(t);
            q->next = p->next;
            p->next = q;
            update(p); update(q);
            middle = q->key[0]; // Copy, not remove, the leaf separator.
            return q;
        }
        int i = childIndex(p, x);
        Node* q = insertRec(p->child[i], x, middle);
        if (q != nullptr) p->child.insert(p->child.begin() + i + 1, q);
        update(p);
        if (q == nullptr) return nullptr;
        if ((int)p->key.size() < 2*t) return nullptr;
        Node* r = new Node(false);
        middle = p->key[t - 1]; // Move the separator into the parent.
        r->key.assign(p->key.begin() + t, p->key.end());
        r->child.assign(p->child.begin() + t, p->child.end());
        p->key.resize(t - 1);
        p->child.resize(t);
        update(p); update(r);
        return r;
    }
    void borrowLeft(Node* p, int i) {
        Node* a = p->child[i];
        Node* b = p->child[i - 1];
        if (a->leaf) {
            a->key.insert(a->key.begin(), b->key.back());
            b->key.pop_back();
        } else {
            a->child.insert(a->child.begin(), b->child.back());
            b->child.pop_back();
        }
        update(a); update(b);
    }
    void borrowRight(Node* p, int i) {
        Node* a = p->child[i];
        Node* b = p->child[i + 1];
        if (a->leaf) {
            a->key.push_back(b->key[0]);
            b->key.erase(b->key.begin());
        } else {
            a->child.push_back(b->child[0]);
            b->child.erase(b->child.begin());
        }
        update(a); update(b);
    }
    void merge(Node* p, int i) {
        Node* a = p->child[i];
        Node* b = p->child[i + 1];
        if (a->leaf) {
            a->key.insert(a->key.end(), b->key.begin(), b->key.end());
            a->next = b->next;
        } else {
            a->child.insert(a->child.end(), b->child.begin(), b->child.end());
        }
        p->child.erase(p->child.begin() + i + 1);
        delete b;
        update(a);
    }
    void eraseRec(Node* p, int x) {
        if (p->leaf) {
            auto it = std::lower_bound(p->key.begin(), p->key.end(), x);
            p->key.erase(it); // The key exists: checked before descent.
        } else {
            int i = childIndex(p, x);
            eraseRec(p->child[i], x);
            if ((int)p->child[i]->key.size() < t - 1) {
                if (i > 0 && (int)p->child[i - 1]->key.size() >= t) borrowLeft(p, i);
                else if (i + 1 < (int)p->child.size() &&
                         (int)p->child[i + 1]->key.size() >= t) borrowRight(p, i);
                else if (i > 0) merge(p, i - 1);
                else merge(p, i);
            }
        }
        update(p);
    }
    void destroy(Node* p) {
        if (p == nullptr) return;
        for (Node* q : p->child) destroy(q);
        delete p;
    }
public:
    BPlusTree() = default;
    ~BPlusTree() { destroy(root); }
    BPlusTree(const BPlusTree&) = delete;
    BPlusTree& operator=(const BPlusTree&) = delete;
    bool contains(int x) const {
        Node* p = root;
        if (p == nullptr) return false;
        while (!p->leaf) p = p->child[childIndex(p, x)];
        return std::binary_search(p->key.begin(), p->key.end(), x);
    }
    bool insert(int x) {
        if (contains(x)) return false;
        if (root == nullptr) root = new Node(true);
        int middle;
        Node* q = insertRec(root, x, middle);
        if (q != nullptr) {
            Node* p = new Node(false);
            p->key.push_back(middle);
            p->child.push_back(root);
            p->child.push_back(q);
            root = p;
            update(root);
        }
        return true;
    }
    bool erase(int x) {
        if (!contains(x)) return false;
        eraseRec(root, x);
        if (root->key.empty()) {
            Node* p = root;
            root = p->leaf ? nullptr : p->child[0];
            delete p;
        }
        return true;
    }
    void printLeaves() const {
        Node* p = root;
        if (p == nullptr) return;
        while (!p->leaf) p = p->child[0];
        while (p != nullptr) {
            std::cout << '[';
            for (int x : p->key) std::cout << x << ' ';
            std::cout << "] ";
            p = p->next;
        }
        std::cout << '\n';
    }
};

int main() {
    BPlusTree t;
    for (int x : {8, 3, 11, 1, 5, 10, 14, 2, 4, 6, 7, 9, 12, 13, 15})
        t.insert(x);
    for (int i = 1; i <= 15; ++i) assert(t.contains(i));
    assert(!t.contains(16));
    t.printLeaves();
    t.erase(8); t.erase(1); t.erase(14);
    assert(!t.contains(8) && !t.contains(1) && !t.contains(14));
    t.printLeaves();
}
