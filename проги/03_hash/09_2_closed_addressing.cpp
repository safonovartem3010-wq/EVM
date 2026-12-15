#include <iostream>
#include <string>

class CHashSet {
    struct Node {
        std::string word;
        Node* next;
    };
    Node** table;
    int capacity, len;

    int hash(const std::string& word, int size) const {
        long long result = 0;
        for (int i = 0; i < (int)word.size(); ++i)
            result = (result * 31 + (unsigned char)word[i]) % size;
        return (int)result;
    }

    void rehash(int newCap) {
        Node** b = new Node*[newCap]{};
        for (int i = 0; i < capacity; ++i) {
            Node* p = table[i];
            while (p != nullptr) {
                Node* q = p->next;
                int j = hash(p->word, newCap);
                p->next = b[j];
                b[j] = p;
                p = q;
            }
        }
        delete[] table;
        table = b;
        capacity = newCap;
    }

public:
    CHashSet() : table(new Node*[8]{}), capacity(8), len(0) {}
    ~CHashSet() {
        for (int i = 0; i < capacity; ++i) {
            while (table[i] != nullptr) {
                Node* p = table[i];
                table[i] = p->next;
                delete p;
            }
        }
        delete[] table;
    }
    CHashSet(const CHashSet&) = delete;
    CHashSet& operator=(const CHashSet&) = delete;
    int size() const { return len; }

    bool contains(const std::string& word) const {
        int i = hash(word, capacity);
        for (Node* p = table[i]; p != nullptr; p = p->next)
            if (p->word == word) return true;
        return false;
    }

    bool insert(const std::string& word) {
        if (contains(word)) return false;
        if (len == capacity) rehash(capacity * 2);
        int i = hash(word, capacity);
        table[i] = new Node{word, table[i]};
        ++len;
        return true;
    }

    bool erase(const std::string& word) {
        int i = hash(word, capacity);
        Node* p = table[i];
        Node* prev = nullptr;
        while (p != nullptr && p->word != word) {
            prev = p;
            p = p->next;
        }
        if (p == nullptr) return false;
        if (prev == nullptr) table[i] = p->next;
        else prev->next = p->next;
        delete p;
        --len;
        return true;
    }
};

int main() {
    CHashSet s;
    s.insert("abc");
    s.insert("xyz");
    s.insert("abc");
    s.erase("abc");
    std::cout << s.contains("abc") << ' ' << s.contains("xyz") << '\n';
    std::cout << "Size: " << s.size() << '\n';
}
