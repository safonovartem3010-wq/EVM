#include <iostream>
#include <cassert>
#include <stdexcept>
#include <cstddef>

class BSTree {
public:
    struct Node {
        int key;
        Node* left;
        Node* right;
        Node* parent;

        Node(int x, Node* p = nullptr);
    };

private:
    Node* root;
    std::size_t count;

    Node* findNode(int x) const;
    static Node* minNode(Node* p);
    void replaceNode(Node* oldNode, Node* child);

public:
    BSTree();
    ~BSTree();

    BSTree(const BSTree&) = delete;
    BSTree& operator=(const BSTree&) = delete;

    const Node* minimum() const;
    const Node* maximum() const;
    const Node* next(int x) const;
    const Node* prev(int x) const;
    bool empty() const;
    std::size_t size() const;
    bool contains(int x) const;
    bool insert(int x);
    bool erase(int x);
    void clear();
};

BSTree::Node* BSTree::findNode(int x) const {
    Node* p = root;
    while (p != nullptr) {
        if (x < p->key)
            p = p->left;
        else if (p->key < x)
            p = p->right;
        else
            return p;
    }
    return nullptr;
}

bool BSTree::contains(int x) const {
    return findNode(x) != nullptr;
}

bool BSTree::insert(int x) {
    if (root == nullptr) {
        root = new Node(x);
        ++count;
        return true;
    }

    Node* p = root;
    while (true) {
        if (x < p->key) {
            if (p->left != nullptr)
                p = p->left;
            else {
                p->left = new Node(x, p);
                ++count;
                return true;
            }
        } else if (p->key < x) {
            if (p->right != nullptr)
                p = p->right;
            else {
                p->right = new Node(x, p);
                ++count;
                return true;
            }
        } else {
            return false;
        }
    }
}

BSTree::Node::Node(int x, Node* p)
    : key(x), left(nullptr), right(nullptr), parent(p) {}
BSTree::BSTree() : root(nullptr), count(0) {}
BSTree::~BSTree() { clear(); }
bool BSTree::empty() const { return root == nullptr; }
std::size_t BSTree::size() const { return count; }

BSTree::Node* BSTree::minNode(Node* p) {
    while (p != nullptr && p->left != nullptr) p = p->left;
    return p;
}
void BSTree::replaceNode(Node* oldNode, Node* child) {
    if (oldNode->parent == nullptr) root = child;
    else if (oldNode == oldNode->parent->left) oldNode->parent->left = child;
    else oldNode->parent->right = child;
    if (child != nullptr) child->parent = oldNode->parent;
}

bool BSTree::erase(int x) {
    Node* p = findNode(x);
    if (p == nullptr) return false;
    if (p->left != nullptr && p->right != nullptr) {
        Node* q = minNode(p->right);
        p->key = q->key;
        p = q;
    }
    Node* child = p->left != nullptr ? p->left : p->right;
    replaceNode(p, child);
    delete p;
    --count;
    return true;
}

void destroy(BSTree::Node* p) {
    if (p == nullptr) return;
    destroy(p->left);
    destroy(p->right);
    delete p;
}
void BSTree::clear() {
    destroy(root);
    root = nullptr;
    count = 0;
}

const BSTree::Node* minNode(const BSTree::Node* p) {
    while (p != nullptr &&
           p->left != nullptr) {
        p = p->left;
    }
    return p;
}

const BSTree::Node* maxNode(const BSTree::Node* p) {
    while (p != nullptr &&
           p->right != nullptr) {
        p = p->right;
    }
    return p;
}

const BSTree::Node* nextNode(const BSTree::Node* p) {
    if (p == nullptr) {
        return nullptr;
    }

    if (p->right != nullptr) {
        return minNode(p->right);
    }

    while (p->parent != nullptr &&
           p == p->parent->right) {
        p = p->parent;
    }

    return p->parent;
}

const BSTree::Node* prevNode(const BSTree::Node* p) {
    if (p == nullptr) {
        return nullptr;
    }

    if (p->left != nullptr) {
        return maxNode(p->left);
    }

    while (p->parent != nullptr &&
           p == p->parent->left) {
        p = p->parent;
    }

    return p->parent;
}

const BSTree::Node* BSTree::minimum() const { return minNode(root); }
const BSTree::Node* BSTree::maximum() const { return maxNode(root); }
const BSTree::Node* BSTree::next(int x) const { return nextNode(findNode(x)); }
const BSTree::Node* BSTree::prev(int x) const { return prevNode(findNode(x)); }

int main() {
    BSTree t;
    for (int x : {8, 3, 10, 1, 6, 14, 4, 7, 13}) t.insert(x);
    std::cout << "Search 6: " << t.contains(6) << '\n';
    std::cout << "Min: " << t.minimum()->key << '\n';
    std::cout << "Max: " << t.maximum()->key << '\n';
    std::cout << "Next of 6: " << t.next(6)->key << '\n';
    std::cout << "Prev of 6: " << t.prev(6)->key << '\n';
    t.erase(8); t.erase(1); t.erase(14);
    assert(!t.contains(8) && !t.contains(1) && !t.contains(14));
    for (const BSTree::Node* p = t.minimum(); p != nullptr; p = t.next(p->key))
        std::cout << p->key << ' ';
    std::cout << '\n';
}
