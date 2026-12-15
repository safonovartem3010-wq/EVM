#include <iostream>
#include <string>

class CHashSet {
    struct Cell {
        std::string word;
        int state = 0; // 0: empty, 1: occupied, 2: deleted
    };
    Cell* table;
    int capacity, len, deleted;

    int hash(const std::string& word, int size) const {
        long long result = 0;
        for (int i = 0; i < (int)word.size(); ++i)
            result = (result * 31 + (unsigned char)word[i]) % size;
        return (int)result;
    }

    int findIndex(const std::string& word) const {
        int i = hash(word, capacity);
        for (int k = 0; k < capacity; ++k) {
            if (table[i].state == 0) return -1;
            if (table[i].state == 1 && table[i].word == word) return i;
            i = (i + 1) % capacity;
        }
        return -1;
    }

    void insertNew(const std::string& word) {
        int i = hash(word, capacity);
        while (table[i].state == 1) i = (i + 1) % capacity;
        if (table[i].state == 2) --deleted;
        table[i].word = word;
        table[i].state = 1;
        ++len;
    }

    void rehash(int newCap) {
        Cell* old = table;
        int oldCap = capacity;
        table = new Cell[newCap];
        capacity = newCap;
        len = deleted = 0;
        for (int i = 0; i < oldCap; ++i)
            if (old[i].state == 1) insertNew(old[i].word);
        delete[] old;
    }

public:
    CHashSet() : table(new Cell[8]), capacity(8), len(0), deleted(0) {}
    ~CHashSet() { delete[] table; }
    CHashSet(const CHashSet&) = delete;
    CHashSet& operator=(const CHashSet&) = delete;
    int size() const { return len; }
    bool contains(const std::string& word) const { return findIndex(word) != -1; }

    bool insert(const std::string& word) {
        if (contains(word)) return false;
        if (len + deleted + 1 > capacity / 2) {
            if (len + 1 > capacity / 4) rehash(capacity * 2);
            else rehash(capacity);
        }
        insertNew(word);
        return true;
    }

    bool erase(const std::string& word) {
        int i = findIndex(word);
        if (i == -1) return false;
        table[i].state = 2;
        table[i].word.clear();
        --len;
        ++deleted;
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
