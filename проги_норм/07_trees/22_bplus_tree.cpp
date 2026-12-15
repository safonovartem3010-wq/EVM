#include <iostream>

class BPlusTree {
    struct Node {
        bool leaf;
        int cnt = 0;
        int key[4];
        Node* child[5];
        Node* next = nullptr;
        int first = 0;
        Node(bool isLeaf) : leaf(isLeaf) {}
    };
    Node* root = nullptr;

    int childIndex(Node* p, int x) {
        int i = 0;
        while (i < p->cnt && x >= p->key[i]) i++;
        return i;
    }

    void update(Node* p) {
        if (p->leaf) {
            if (p->cnt > 0) p->first = p->key[0];
        } else {
            p->first = p->child[0]->first;
            for (int i = 0; i < p->cnt; i++)
                p->key[i] = p->child[i + 1]->first;
        }
    }

    Node* insertRec(Node* p, int x) {
        if (p->leaf) {
            int i = p->cnt;
            while (i > 0 && p->key[i - 1] > x) {
                p->key[i] = p->key[i - 1];
                i--;
            }
            p->key[i] = x;
            p->cnt++;
        } else {
            int i = childIndex(p, x);
            Node* q = insertRec(p->child[i], x);
            if (q != nullptr) {
                for (int j = p->cnt; j > i; j--)
                    p->child[j + 1] = p->child[j];
                p->child[i + 1] = q;
                p->cnt++;
            }
        }
        update(p);
        if (p->cnt < 4) return nullptr;

        Node* q = new Node(p->leaf);
        if (p->leaf) {
            q->cnt = 2;
            q->key[0] = p->key[2];
            q->key[1] = p->key[3];
            p->cnt = 2;
            q->next = p->next;
            p->next = q;
        } else {
            q->cnt = 2;
            for (int i = 0; i < 3; i++) q->child[i] = p->child[i + 2];
            p->cnt = 1;
        }
        update(p);
        update(q);
        return q;
    }

    void borrowLeft(Node* p, int i) {
        Node* a = p->child[i];
        Node* b = p->child[i - 1];
        if (a->leaf) {
            for (int j = a->cnt; j > 0; j--) a->key[j] = a->key[j - 1];
            a->key[0] = b->key[b->cnt - 1];
        } else {
            for (int j = a->cnt + 1; j > 0; j--) a->child[j] = a->child[j - 1];
            a->child[0] = b->child[b->cnt];
        }
        a->cnt++;
        b->cnt--;
        update(a);
        update(b);
    }

    void borrowRight(Node* p, int i) {
        Node* a = p->child[i];
        Node* b = p->child[i + 1];
        if (a->leaf) {
            a->key[a->cnt] = b->key[0];
            for (int j = 0; j < b->cnt - 1; j++) b->key[j] = b->key[j + 1];
        } else {
            a->child[a->cnt + 1] = b->child[0];
            for (int j = 0; j < b->cnt; j++) b->child[j] = b->child[j + 1];
        }
        a->cnt++;
        b->cnt--;
        update(a);
        update(b);
    }

    void merge(Node* p, int i) {
        Node* a = p->child[i];
        Node* b = p->child[i + 1];
        if (a->leaf) {
            for (int j = 0; j < b->cnt; j++) a->key[a->cnt + j] = b->key[j];
            a->cnt += b->cnt;
            a->next = b->next;
        } else {
            for (int j = 0; j <= b->cnt; j++) a->child[a->cnt + 1 + j] = b->child[j];
            a->cnt += b->cnt + 1;
        }
        for (int j = i + 1; j < p->cnt; j++) p->child[j] = p->child[j + 1];
        p->cnt--;
        delete b;
        update(a);
    }

    void eraseRec(Node* p, int x) {
        if (p->leaf) {
            int i = 0;
            while (p->key[i] != x) i++;
            for (int j = i; j < p->cnt - 1; j++) p->key[j] = p->key[j + 1];
            p->cnt--;
        } else {
            int i = childIndex(p, x);
            eraseRec(p->child[i], x);
            if (p->child[i]->cnt == 0) {
                if (i > 0 && p->child[i - 1]->cnt >= 2) borrowLeft(p, i);
                else if (i < p->cnt && p->child[i + 1]->cnt >= 2) borrowRight(p, i);
                else if (i > 0) merge(p, i - 1);
                else merge(p, i);
            }
        }
        update(p);
    }

    void destroy(Node* p) {
        if (p == nullptr) return;
        if (!p->leaf)
            for (int i = 0; i <= p->cnt; i++) destroy(p->child[i]);
        delete p;
    }

public:
    ~BPlusTree() { destroy(root); }
    BPlusTree() = default;
    BPlusTree(const BPlusTree&) = delete;
    BPlusTree& operator=(const BPlusTree&) = delete;

    bool contains(int x) {
        Node* p = root;
        if (p == nullptr) return false;
        while (!p->leaf) p = p->child[childIndex(p, x)];
        for (int i = 0; i < p->cnt; i++)
            if (p->key[i] == x) return true;
        return false;
    }

    bool insert(int x) {
        if (contains(x)) return false;
        if (root == nullptr) root = new Node(true);
        Node* q = insertRec(root, x);
        if (q != nullptr) {
            Node* p = new Node(false);
            p->cnt = 1;
            p->child[0] = root;
            p->child[1] = q;
            root = p;
            update(root);
        }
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

    void printLeaves() {
        Node* p = root;
        if (p == nullptr) return;
        while (!p->leaf) p = p->child[0];
        while (p != nullptr) {
            std::cout << '[';
            for (int i = 0; i < p->cnt; i++) std::cout << p->key[i] << ' ';
            std::cout << "] ";
            p = p->next;
        }
        std::cout << '\n';
    }
};

int main() {
    BPlusTree t;
    int a[] = {8, 3, 11, 1, 5, 10, 14, 2, 4, 6, 7, 9, 12, 13, 15};
    for (int i = 0; i < 15; i++) t.insert(a[i]);
    t.printLeaves();
    t.erase(8);
    t.printLeaves();
}
