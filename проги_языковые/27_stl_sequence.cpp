#include <vector>
#include <deque>
#include <list>
#include <forward_list>
#include <array>
#include <stack>
#include <queue>
#include <algorithm>
#include <iterator>
#include <iostream>
#include <cstddef>

// vector — динамический массив
void vector_example() {
    std::vector<int> a;             // Пустой вектор
    std::vector<int> b(3);          // 0, 0, 0
    std::vector<int> c(3, 7);       // 7, 7, 7
    std::vector<int> v = {1, 2, 3};
    std::vector<int> w(v);          // Копия

    v.push_back(4);                 // Добавление в конец
    v.emplace_back(5);              // Создание элемента в конце
    v.pop_back();                   // Удаление последнего
    v[1] = 7;                       // Доступ по индексу
    v.at(1) = 2;                    // С проверкой границ
    std::cout << v.front() << ' '; std::cout << v.back() << ' ';            // Первый и последний
    std::cout << v.size() << ' '; std::cout << v.empty() << ' ';
    std::cout << v.capacity() << ' ';                   // Вместимость
    v.reserve(100);                 // Изменение вместимости
    v.resize(5);                    // Изменение размера
    v.insert(v.begin() + 1, 8);      // Вставка перед итератором
    v.erase(v.begin() + 1);          // Удаление по итератору
    v.assign(3, 7);                 // Заменить содержимое
    v.swap(w);
    v.clear();
}

// deque — двусторонняя очередь
void deque_example() {
    std::deque<int> d = {2, 3};
    d.push_front(1); d.push_back(4);
    d.pop_front(); d.pop_back();
    d[0] = 5; d.at(0) = 2;
    std::cout << d.front() << ' '; std::cout << d.back() << ' ';
    d.insert(d.begin() + 1, 9);
    d.erase(d.begin() + 1);
    std::cout << d.size() << ' '; std::cout << d.empty() << ' '; d.resize(4);
    for (std::deque<int>::iterator it = d.begin(); it != d.end(); ++it)
        std::cout << *it << ' ';
    d.clear();
}

// list — двусвязный список
void list_example() {
    std::list<int> l = {2, 3};
    l.push_front(1); l.push_back(4);
    l.pop_front(); l.pop_back();
    std::cout << l.front() << ' '; std::cout << l.back() << ' '; std::cout << l.size() << ' '; std::cout << l.empty() << ' ';
    std::list<int>::iterator it = l.begin();
    ++it;
    it = l.insert(it, 5);           // Вставка перед итератором
    it = l.erase(it);               // Возвращает следующий итератор
    l.remove(2);                    // Удалить все двойки
    l.push_back(3);
    l.unique();                     // Удалить соседние повторы
    l.reverse(); l.sort();
    std::list<int> other = {7, 8};
    l.splice(l.end(), other);        // Перенос узлов
    for (it = l.begin(); it != l.end(); ++it)
        std::cout << *it << ' ';
    l.clear();
}

// forward_list — односвязный список
void forward_list_example() {
    std::forward_list<int> l = {2, 3};
    l.push_front(1); l.pop_front();
    std::cout << l.front() << ' '; std::cout << l.empty() << ' ';
    std::forward_list<int>::iterator it = l.before_begin();
    l.insert_after(it, 5);           // Вставка после позиции
    l.erase_after(it);              // Удаление после позиции
    l.remove(2); l.reverse(); l.sort(); l.unique();
    for (it = l.begin(); it != l.end(); ++it)
        std::cout << *it << ' ';
    l.clear();
    // Нет size(), back(), push_back(), pop_back(), --it.
}

// array — массив фиксированного размера
void array_example() {
    std::array<int, 3> a = {1, 2, 3};
    a[0] = 5; a.at(1) = 7;
    std::cout << a.front() << ' '; std::cout << a.back() << ' '; std::cout << a.size() << ' '; std::cout << a.empty() << ' ';
    a.fill(7);
    for (std::array<int, 3>::iterator it = a.begin(); it != a.end(); ++it)
        std::cout << *it << ' ';
    // Размер изменить нельзя.
}

// Адаптеры: стек и очередь (итераторов нет)
void adapters_example() {
    std::stack<int> s(std::deque<int>{1, 2, 3});
    s.push(4); std::cout << s.top() << ' '; s.pop(); std::cout << s.size() << ' '; std::cout << s.empty() << ' ';
    std::queue<int> q(std::deque<int>{1, 2, 3});
    q.push(4); std::cout << q.front() << ' '; std::cout << q.back() << ' '; q.pop(); std::cout << q.size() << ' '; std::cout << q.empty() << ' ';
}

// Итераторы
void iterators_example() {
    std::vector<int> v = {10, 20, 30};
    for (std::vector<int>::iterator it = v.begin(); it != v.end(); ++it)
        std::cout << *it << ' ';
    std::vector<int>::iterator it = v.begin();
    *it = 5; ++it; --it; it += 2;
    std::cout << it - v.begin();     // Расстояние между итераторами
    std::vector<int>::const_iterator ci = v.cbegin();
    std::cout << *ci;               // Только чтение
    for (std::vector<int>::reverse_iterator r = v.rbegin(); r != v.rend(); ++r)
        std::cout << *r << ' ';
    std::vector<int>::const_reverse_iterator cr = v.crbegin();
    std::cout << *cr;
    // end(), cend(), rend(), crend() разыменовывать нельзя.
    // vector, deque, array: произвольный доступ; list: ++ и --;
    // forward_list: только движение вперёд.
    // При перевыделении памяти vector старые итераторы недействительны.
    // У list и forward_list erase делает недействительным удалённый итератор.
    for (it = v.begin(); it != v.end(); ) {
        if (*it == 20) it = v.erase(it);
        else ++it;
    }
    std::sort(v.begin(), v.end());
    it = std::find(v.begin(), v.end(), 30);
    if (it != v.end()) std::cout << *it;
}

// Итераторы ввода, вывода и вставки
void stream_iterators() {
    std::istream_iterator<int> first(std::cin), last;
    std::ostream_iterator<int> out(std::cout, " ");
    std::copy(first, last, out);     // Чтение до конца ввода
}

void insertion_iterators() {
    int a[] = {1, 2, 3};
    std::vector<int> v;
    std::copy(a, a + 3, std::back_inserter(v));
    std::list<int> l;
    std::copy(a, a + 3, std::front_inserter(l));
    std::copy(a, a + 3, std::inserter(l, l.begin()));
}

// Простой собственный итератор для массива
struct It {
    typedef std::forward_iterator_tag iterator_category;
    typedef int value_type;
    typedef std::ptrdiff_t difference_type;
    typedef int* pointer;
    typedef int& reference;
    int* p = nullptr;
    int& operator*() const { return *p; }
    int* operator->() const { return p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It old = *this; ++p; return old; }
    bool operator==(const It& b) const { return p == b.p; }
    bool operator!=(const It& b) const { return p != b.p; }
};

void own_iterator() {
    int a[] = {1, 2, 3};
    for (It it{a}; it != It{a + 3}; ++it)
        std::cout << *it << ' ';
}
