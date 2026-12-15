#include <vector>
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>
#include <iostream>

// Куча с максимумом в корне
void max_heap_example() {
    std::vector<int> v = {4, 1, 7, 3};
    std::make_heap(v.begin(), v.end()); // Построить кучу, O(N)
    std::cout << v.front() << ' ';            // Максимум, O(1)

    v.push_back(9);                    // Добавить в конец
    std::push_heap(v.begin(), v.end()); // Поднять элемент, O(log N)

    std::pop_heap(v.begin(), v.end());  // Перенести максимум в конец, O(log N)
    int x = v.back();                  // Получить максимум
    v.pop_back();                     // Удалить его
    std::cout << x;

    bool ok = std::is_heap(v.begin(), v.end()); // Проверка, O(N)
    std::cout << ok;
    std::sort_heap(v.begin(), v.end()); // Сортировка по возрастанию, O(N log N)
    // После sort_heap диапазон в общем случае уже не куча.
}

// Куча с минимумом в корне
void min_heap_example() {
    std::vector<int> v = {4, 1, 7, 3};
    std::make_heap(v.begin(), v.end(), std::greater<int>());
    std::cout << v.front() << ' ';            // Минимум
    v.push_back(0);
    std::push_heap(v.begin(), v.end(), std::greater<int>());
    std::pop_heap(v.begin(), v.end(), std::greater<int>());
    int x = v.back(); v.pop_back();
    std::cout << x;
    std::cout << std::is_heap(v.begin(), v.end(), std::greater<int>());
    std::sort_heap(v.begin(), v.end(), std::greater<int>()); // По убыванию
}

// Те же алгоритмы для обычного массива
void array_heap_example() {
    int a[5] = {4, 1, 7, 3};
    int n = 4;
    std::make_heap(a, a + n);
    a[n++] = 9;
    std::push_heap(a, a + n);
    std::pop_heap(a, a + n);
    int x = a[--n];
    std::cout << x;
    std::sort_heap(a, a + n);
}

// Просеивание вниз в куче с максимумом
void down(int* a, int n, int i) {
    while (i < n / 2) {
        int j = 2*i + 1;
        if (j + 1 < n && a[j + 1] > a[j]) ++j;
        if (a[i] >= a[j]) break;
        std::swap(a[i], a[j]);
        i = j;
    }
}

// Просеивание вверх после увеличения элемента
void up(int* a, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (a[p] >= a[i]) break;
        std::swap(a[p], a[i]);
        i = p;
    }
}

// Построение снизу вверх, O(N)
void build_heap(int* a, int n) {
    for (int i = n/2 - 1; i >= 0; --i)
        down(a, n, i);
}

void change_element() {
    int a[] = {9, 7, 8, 2, 5, 1};
    a[3] += 10; up(a, 3);  // Увеличение: вверх
    a[0] -= 10; down(a, 6, 0); // Уменьшение: вниз
    // В STL нет общего метода изменения приоритета по индексу.
}

// Приоритетная очередь — адаптер, автоматически поддерживает кучу
void priority_queue_example() {
    std::priority_queue<int> q;
    q.push(4); q.push(1); q.push(7);
    std::cout << q.top() << ' ';              // Максимум, O(1)
    q.pop();                          // Удаление, O(log N)
    std::cout << q.size() << ' '; std::cout << q.empty() << ' ';

    std::priority_queue<int, std::vector<int>, std::greater<int>> p;
    p.push(4); p.push(1); p.push(7);
    std::cout << p.top() << ' ';              // Минимум
    p.pop();
    // top и pop требуют непустой очереди; pop ничего не возвращает.
    // Итераторов и доступа по индексу нет.
}

// Куча использует диапазон [first, last) и итераторы произвольного доступа.
// Алгоритмы кучи не меняют размер контейнера, только переставляют элементы.
// push в priority_queue на vector: O(log N) амортизированно.
