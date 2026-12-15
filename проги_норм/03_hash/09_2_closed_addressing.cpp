#include <string>

class CHashSet {
private:
    struct Node {
        std::string word;
        Node* next;
    };
    Node** table;
    int capacity;
    int len;

    int hash(const std::string& word, int size) const;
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
