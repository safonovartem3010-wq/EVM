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

int main() {}
