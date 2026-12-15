#include <string>

class CHashSet {
private:
    struct Cell {
        std::string word;
        int state = 0; // 0 — пусто, 1 — занято, 2 — удалено
    };
    Cell* table;
    int capacity;
    int len;
    int deleted;

    int hash(const std::string& word, int size) const;
    int findIndex(const std::string& word) const;
    void insertNew(const std::string& word);
    void rehash(int newCap);

public:
    CHashSet();
    ~CHashSet();
    CHashSet(const CHashSet&) = delete;
    CHashSet& operator=(const CHashSet&) = delete;
    int size() const;
    bool contains(const std::string& word) const;
    bool insert(const std::string& word);
    bool erase(const std::string& word);
};

int main() {}
