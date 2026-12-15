#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <functional>
#include <utility>
#include <iterator>
#include <iostream>

// set — множество уникальных ключей
void set_example() {
    std::set<int> s = {3, 1, 2, 2};  // 1, 2, 3
    std::pair<std::set<int>::iterator, bool> r = s.insert(4);
    if (r.second) std::cout << *r.first; // Вставка успешна
    s.emplace(5);
    std::set<int>::iterator it = s.find(2);
    if (it != s.end()) std::cout << *it;
    std::cout << s.count(2) << ' ';                     // 0 или 1
    it = s.lower_bound(2);          // Первый >= 2
    it = s.upper_bound(2);          // Первый > 2
    (void)s.equal_range(2);               // Пара нижней и верхней границ
    s.erase(2);                     // Удаление по ключу
    s.erase(s.begin());             // Удаление по итератору
    std::cout << s.size() << ' '; std::cout << s.empty() << ' ';
    for (it = s.begin(); it != s.end(); ++it)
        std::cout << *it << ' ';    // Ключ менять нельзя
    std::set<int>::const_iterator ci = s.cbegin();
    std::cout << *ci;
    for (std::set<int>::reverse_iterator ri = s.rbegin(); ri != s.rend(); ++ri)
        std::cout << *ri << ' ';
    it = s.end(); --it;              // Последний элемент
    s.erase(s.begin(), s.end());    // Удаление диапазона
}

// multiset — множество с повторениями
void multiset_example() {
    std::multiset<int> s = {1, 3, 3, 5};
    s.insert(3); s.emplace(7);
    std::cout << s.count(3) << ' ';                     // Число троек
    std::multiset<int>::iterator it = s.find(3);
    if (it != s.end()) s.erase(it); // Удалить одну тройку
    auto r = s.equal_range(3);
    for (it = r.first; it != r.second; ++it)
        std::cout << *it << ' ';
    s.erase(3);                     // Удалить все тройки
    s.clear();
}

// map — словарь, уникальные ключи
void map_example() {
    std::map<int, double> m = {{1, 2.5}, {2, 3.5}};
    std::pair<int, double> p(3, 4.5);
    m.insert(p);                    // p.first — ключ, p.second — значение
    m.insert({3, 9.0});             // Ключ уже есть: значение не меняется
    m.emplace(4, 5.5);
    m[5] = 10;                      // Создание или изменение значения
    m.at(5) = 7;                    // Если ключа нет, исключение
    std::map<int, double>::iterator it = m.find(5);
    if (it != m.end()) it->second = 8;
    // it->first менять нельзя; it->second можно.
    for (it = m.begin(); it != m.end(); ++it)
        std::cout << it->first << ' ' << it->second << '\n';
    std::cout << m.count(5) << ' '; (void)m.lower_bound(2); (void)m.upper_bound(2); (void)m.equal_range(2);
    m.erase(5); std::cout << m.size() << ' '; std::cout << m.empty() << ' '; m.clear();
}

// multimap — словарь с повторяющимися ключами
void multimap_example() {
    std::multimap<int, int> m = {{1, 10}, {1, 20}};
    m.insert({1, 30}); m.emplace(2, 40);
    std::cout << m.count(1) << ' ';
    auto r = m.equal_range(1);
    for (auto it = r.first; it != r.second; ++it)
        std::cout << it->first << ' ' << it->second << '\n';
    m.erase(1);                     // Удалить все записи с ключом 1
    // Нет operator[] и at().
}

// Компаратор задаёт порядок ключей
struct Cmp {
    bool operator()(int a, int b) const { return a > b; }
};

void comparators_example() {
    std::set<int, std::less<int>> a = {1, 3, 2};    // По возрастанию
    std::set<int, std::greater<int>> b = {1, 3, 2}; // По убыванию
    std::set<int, Cmp> c = {1, 3, 2};
    // lower_bound и upper_bound работают в порядке компаратора.
}

// unordered_set — хеш-множество уникальных ключей
void unordered_set_example() {
    std::unordered_set<int> s = {1, 2, 3};
    s.insert(4); s.emplace(5);
    std::unordered_set<int>::iterator it = s.find(2);
    if (it != s.end()) s.erase(it);
    std::cout << s.count(3) << ' '; s.erase(3);
    s.reserve(100);                 // Место для элементов
    s.rehash(200);                  // Перестройка корзин
    std::cout << s.bucket_count() << ' '; std::cout << s.load_factor() << ' '; s.max_load_factor(0.75f);
    std::cout << s.bucket(1) << ' ';                    // Номер корзины ключа
    for (it = s.begin(); it != s.end(); ++it)
        std::cout << *it << ' ';
    std::cout << s.size() << ' '; std::cout << s.empty() << ' '; s.clear();
}

// unordered_multiset — хеш-множество с повторениями
void unordered_multiset_example() {
    std::unordered_multiset<int> s = {1, 1, 2};
    s.insert(1); s.emplace(3); std::cout << s.count(1) << ' ';
    auto r = s.equal_range(1);
    for (auto it = r.first; it != r.second; ++it)
        std::cout << *it << ' ';
    s.erase(1);
}

// unordered_map — хеш-словарь с уникальными ключами
void unordered_map_example() {
    std::unordered_map<int, int> m = {{1, 10}, {2, 20}};
    m.insert({3, 30}); m.emplace(4, 40);
    m[1] = 50; m.at(2) = 60;
    auto it = m.find(1);
    if (it != m.end()) it->second = 70;
    for (it = m.begin(); it != m.end(); ++it)
        std::cout << it->first << ' ' << it->second << '\n';
    std::cout << m.count(1) << ' '; m.erase(1); m.reserve(100);
}

// unordered_multimap — хеш-словарь с повторяющимися ключами
void unordered_multimap_example() {
    std::unordered_multimap<int, int> m = {{1, 10}, {1, 20}};
    m.insert({1, 30}); m.emplace(2, 40); std::cout << m.count(1) << ' ';
    auto r = m.equal_range(1);
    for (auto it = r.first; it != r.second; ++it)
        std::cout << it->first << ' ' << it->second << '\n';
    m.erase(1);
}

// Упорядоченные: двунаправленные итераторы, поиск O(log N).
// Неупорядоченные: однонаправленные итераторы, поиск в среднем O(1).
// У unordered нет lower_bound, upper_bound и обратных итераторов.
// Вставка в дерево сохраняет итераторы; rehash портит итераторы хеш-таблицы.
// erase делает недействительными итераторы удалённых элементов.
