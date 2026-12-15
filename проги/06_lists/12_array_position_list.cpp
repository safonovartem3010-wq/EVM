#include <iostream>
#include <cassert>
#include <stdexcept>
struct ArrayPositionList {
    int a[10];
    int leftCount = 0;
    int rightBegin = 10;

    bool insert_here(int x);
};

bool ArrayPositionList::insert_here(int x) {
    if (leftCount == rightBegin) {
        return false;
    }

    a[leftCount] = x;
    ++leftCount;
    return true;
}

bool move_left(ArrayPositionList& l) {
    if (l.leftCount == 0) return false;
    int x = l.a[--l.leftCount];
    l.a[--l.rightBegin] = x;
    return true;
}
bool move_right(ArrayPositionList& l) {
    if (l.rightBegin == 10) return false;
    int x = l.a[l.rightBegin++];
    l.a[l.leftCount++] = x;
    return true;
}
bool erase_here(ArrayPositionList& l) {
    if (l.rightBegin == 10) return false;
    ++l.rightBegin;
    return true;
}

int main() {
    ArrayPositionList l;
    l.insert_here(1); l.insert_here(3);
    move_left(l);
    l.insert_here(2);
    for (int i = 0; i < l.leftCount; ++i) std::cout << l.a[i] << ' ';
    for (int i = l.rightBegin; i < 10; ++i) std::cout << l.a[i] << ' ';
    std::cout << '\n';
}
