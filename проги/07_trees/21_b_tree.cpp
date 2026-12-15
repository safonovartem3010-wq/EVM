#include <iostream>
#include <stdexcept>
#include <cassert>

// Top-down insertion and deletion. Minimum degree t >= 2.
class B3 {
    struct Node {
        bool leaf;
        int cnt;
        int* key;
        Node** child;
        Node(bool isLeaf, int t) : leaf(isLeaf), cnt(0),
            key(new int[2*t-1]{}), child(new Node*[2*t]{}) {}
        ~Node() { delete[] key; delete[] child; }
    };
    int t;
    Node* root = nullptr;

    void splitChild(Node* p, int i) {
        Node* a = p->child[i];
        Node* b = new Node(a->leaf, t);
        int x = a->key[t - 1];
        b->cnt = t - 1;
        for (int j = 0; j < t - 1; ++j) b->key[j] = a->key[j + t];
        if (!a->leaf)
            for (int j = 0; j < t; ++j) b->child[j] = a->child[j + t];
        a->cnt = t - 1;
        for (int j = p->cnt; j > i; --j) p->child[j + 1] = p->child[j];
        p->child[i + 1] = b;
        for (int j = p->cnt; j > i; --j) p->key[j] = p->key[j - 1];
        p->key[i] = x;
        ++p->cnt;
    }
    void insertNonFull(Node* p, int x) {
        int i = p->cnt - 1;
        if (p->leaf) {
            while (i >= 0 && p->key[i] > x) {
                p->key[i + 1] = p->key[i]; --i;
            }
            p->key[i + 1] = x;
            ++p->cnt;
        } else {
            while (i >= 0 && p->key[i] > x) --i;
            ++i;
            if (p->child[i]->cnt == 2*t-1) {
                splitChild(p, i);
                if (x > p->key[i]) ++i;
            }
            insertNonFull(p->child[i], x);
        }
    }
    int minKey(Node* p) const {
        while (!p->leaf) p = p->child[0];
        return p->key[0];
    }
    int maxKey(Node* p) const {
        while (!p->leaf) p = p->child[p->cnt];
        return p->key[p->cnt - 1];
    }
    void borrowLeft(Node* p, int i) {
        Node* a = p->child[i];
        Node* b = p->child[i - 1];
        for (int j = a->cnt; j > 0; --j) a->key[j] = a->key[j - 1];
        if (!a->leaf) {
            for (int j = a->cnt + 1; j > 0; --j) a->child[j] = a->child[j - 1];
            a->child[0] = b->child[b->cnt];
        }
        a->key[0] = p->key[i - 1];
        p->key[i - 1] = b->key[b->cnt - 1];
        ++a->cnt; --b->cnt;
    }
    void borrowRight(Node* p, int i) {
        Node* a = p->child[i];
        Node* b = p->child[i + 1];
        a->key[a->cnt] = p->key[i];
        p->key[i] = b->key[0];
        if (!a->leaf) a->child[a->cnt + 1] = b->child[0];
        for (int j = 1; j < b->cnt; ++j) b->key[j - 1] = b->key[j];
        if (!b->leaf)
            for (int j = 1; j <= b->cnt; ++j) b->child[j - 1] = b->child[j];
        ++a->cnt; --b->cnt;
    }
    void merge(Node* p, int i) {
        Node* a = p->child[i];
        Node* b = p->child[i + 1];
        int k = a->cnt;
        a->key[k] = p->key[i];
        for (int j = 0; j < b->cnt; ++j) a->key[k + 1 + j] = b->key[j];
        if (!a->leaf)
            for (int j = 0; j <= b->cnt; ++j) a->child[k + 1 + j] = b->child[j];
        a->cnt += b->cnt + 1;
        for (int j = i + 1; j < p->cnt; ++j) p->key[j - 1] = p->key[j];
        for (int j = i + 2; j <= p->cnt; ++j) p->child[j - 1] = p->child[j];
        --p->cnt;
        delete b;
    }
    void eraseRec(Node* p, int x) {
        int i = 0;
        while (i < p->cnt && p->key[i] < x) ++i;
        if (i < p->cnt && p->key[i] == x) {
            if (p->leaf) {
                for (int j = i + 1; j < p->cnt; ++j) p->key[j - 1] = p->key[j];
                --p->cnt;
            } else if (p->child[i]->cnt >= t) {
                p->key[i] = maxKey(p->child[i]);
                eraseRec(p->child[i], p->key[i]);
            } else if (p->child[i + 1]->cnt >= t) {
                p->key[i] = minKey(p->child[i + 1]);
                eraseRec(p->child[i + 1], p->key[i]);
            } else {
                merge(p, i);
                eraseRec(p->child[i], x);
            }
            return;
        }
        if (p->leaf) return;
        if (p->child[i]->cnt == t - 1) {
            if (i > 0 && p->child[i - 1]->cnt >= t) borrowLeft(p, i);
            else if (i < p->cnt && p->child[i + 1]->cnt >= t) borrowRight(p, i);
            else if (i < p->cnt) merge(p, i);
            else { merge(p, i - 1); --i; }
        }
        eraseRec(p->child[i], x);
    }
    void destroy(Node* p) {
        if (p == nullptr) return;
        if (!p->leaf)
            for (int i = 0; i <= p->cnt; ++i) destroy(p->child[i]);
        delete p;
    }
    void print(Node* p) const {
        if (p == nullptr) return;
        for (int i = 0; i < p->cnt; ++i) {
            if (!p->leaf) print(p->child[i]);
            std::cout << p->key[i] << ' ';
        }
        if (!p->leaf) print(p->child[p->cnt]);
    }
public:
    explicit B3(int degree) : t(degree) {
        if (degree < 2) throw std::invalid_argument("degree");
    }
    ~B3() { destroy(root); }
    B3(const B3&) = delete;
    B3& operator=(const B3&) = delete;
    bool contains(int x) const {
        Node* p = root;
        while (p != nullptr) {
            int i = 0;
            while (i < p->cnt && p->key[i] < x) ++i;
            if (i < p->cnt && p->key[i] == x) return true;
            if (p->leaf) return false;
            p = p->child[i];
        }
        return false;
    }
    bool insert(int x) {
        if (contains(x)) return false;
        if (root == nullptr) root = new Node(true, t);
        if (root->cnt == 2*t-1) {
            Node* p = new Node(false, t);
            p->child[0] = root;
            root = p;
            splitChild(root, 0);
        }
        insertNonFull(root, x);
        return true;
    }
    bool erase(int x) {
        if (!contains(x)) return false;
        eraseRec(root, x);
        if (root->cnt == 0) {
            Node* p = root;
            root = p->leaf ? nullptr : p->child[0];
            delete p;
        }
        return true;
    }
    void print() const { print(root); std::cout << '\n'; }
};

int main() {
    B3 t(2);
    for (int x : {8, 3, 10, 1, 6, 14, 4, 7, 13}) t.insert(x);
    t.print();
    t.erase(8); t.erase(1); t.erase(14);
    assert(!t.contains(8) && !t.contains(1) && !t.contains(14));
    t.print();
}
