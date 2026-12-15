#include <memory>
#include <utility>
#include <vector>
#include <iostream>

void unique_example() {
    std::unique_ptr<int> p(new int(5));
    std::unique_ptr<int> q = std::move(p); // p пуст
    q.reset(new int(7));                 // Удаляет старый объект
    int *raw = q.get();                  // Адрес без передачи владения
    raw = q.release();                   // Передача владения
    delete raw;
    std::unique_ptr<int[]> a(new int[10]); // Массив
    auto u = std::make_unique<int>(7);
}

void shared_example() {
    auto s = std::make_shared<int>(5);
    auto t = s;                          // Два владельца
    std::weak_ptr<int> w = s;              // Не владеет объектом
    std::cout << s.use_count() << '\n';
    if (auto z = w.lock()) std::cout << *z;
    t.reset();
    s.reset();                           // Последний владелец исчез
    bool dead = w.expired();
}

struct Node {
    int x;
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;
};

// Правило нуля: не пишем специальные методы, если поля управляют ресурсами.
class Vector {
    std::vector<double> a;
};
