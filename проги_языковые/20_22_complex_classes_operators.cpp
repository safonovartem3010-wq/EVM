// Билет 20. Создание сложных классов: SetZero/Clean/CopyOnly.
// Билет 22. Перегрузка операторов и преобразование типов.
#include <cstddef>
#include <iostream>

// 1. Сложный класс Vector (по билету 20).
class Vector {
    int* v;
    std::size_t n;

    void SetZero() { // Пустое состояние, без освобождения памяти
        v = nullptr;
        n = 0;
    }

    void Clean() { // Освобождение памяти
        delete[] v;
        SetZero();
    }

    void CopyOnly(const Vector& b) { // Глубокое копирование в объект без ресурса
        if (b.n == 0) {
            SetZero();
            return;
        }
        v = new int[b.n];
        n = b.n;
        for (std::size_t i = 0; i < n; ++i)
            v[i] = b.v[i];
    }

public:
    Vector(std::size_t count = 0) { // Обычный конструктор
        SetZero();
        if (count != 0) {
            v = new int[count]{};
            n = count;
        }
    }

    Vector(const Vector& b) { // Конструктор копирования
        CopyOnly(b);
    }

    ~Vector() { // Деструктор
        Clean();
    }

    Vector& operator=(const Vector& b) { // Копирующее присваивание
        if (this != &b) {
            Clean();
            CopyOnly(b);
        }
        return *this;
    }

    Vector operator+(const Vector& b) const { // Сложение векторов
        // Предполагаем одинаковые размеры и отсутствие переполнения int.
        Vector r(n);
        for (std::size_t i = 0; i < n; ++i)
            r.v[i] = v[i] + b.v[i];
        return r;
    }

    void set(std::size_t i, int x) { v[i] = x; }
    int get(std::size_t i) const { return v[i]; }

    // Дополнительный пример перегрузки [] (билет 22).
    // Индекс должен быть допустимым.
    int& operator[](std::size_t i) { return v[i]; }
    const int& operator[](std::size_t i) const { return v[i]; }
};

void example_vector() {
    Vector a(2), b(2), c(2);
    a.set(0, 9); a.set(1, 9);
    b.set(0, 1); b.set(1, 2);
    c.set(0, 3); c.set(1, 4);
    a = b + c;             // operator+, затем operator=; a = (4, 6)
    Vector d(a);           // Конструктор копирования
    d[0] = 10;             // operator[]; массив a не изменяется
    const Vector& e = a;
    std::cout << e[0];     // Константный operator[]
}

// 2. Перегрузка операторов для простого класса (по краткому билету 22).
class Point {
    int x;

public:
    explicit Point(int a) : x(a) {} // int -> Point, только явно

    Point operator+(const Point& b) const { return Point(x + b.x); }
    bool operator==(const Point& b) const { return x == b.x; }
    bool operator<(const Point& b) const { return x < b.x; }

    Point& operator++() { // Префиксный ++: новое значение
        ++x;
        return *this;
    }

    Point operator++(int) { // Постфиксный ++: старое значение
        Point old = *this;
        ++*this;
        return old;
    }

    operator int() const { return x; }                 // Point -> int
    explicit operator bool() const { return x != 0; } // Point -> bool

    friend std::ostream& operator<<(std::ostream& os, const Point& p);
    friend std::istream& operator>>(std::istream& is, Point& p);
};

// Свободные дружественные функции: левый операнд — поток.
std::ostream& operator<<(std::ostream& os, const Point& p) {
    return os << p.x;
}

std::istream& operator>>(std::istream& is, Point& p) {
    return is >> p.x;
}

// Пример свободного бинарного оператора: слева число, справа Point.
Point operator+(int a, const Point& b) {
    return Point(a + static_cast<int>(b));
}

void example_point() {
    Point a(2), b(3);
    Point c = a + b;           // a.operator+(b), c = 5
    Point d = ++c;            // c = 6, d = 6
    Point e = c++;            // c = 7, e = 6
    bool eq = (d == e);       // true
    bool lt = (a < b);        // true
    Point f = 5 + a;          // Свободный operator+(5, a)
    std::cout << f << ' ' << eq << ' ' << lt;
    // std::cin >> a >> b;    // Перегруженный оператор ввода

    int k = c;                // Неявный вызов operator int()
    bool flag = static_cast<bool>(c); // Явное преобразование в bool
    if (c) std::cout << k << ' ' << flag;
    Point p = static_cast<Point>(5); // Явное преобразование int -> Point
    std::cout << p;
    // Point q = 5;           // Ошибка: конструктор explicit
}

// 3. Неявное преобразование в класс через конструктор.
class Number {
    int x;
public:
    Number(int a) : x(a) {}   // Без explicit
    operator int() const { return x; } // Преобразование из класса
};

void example_conversion() {
    Number a = 5;             // int -> Number
    int b = a;                // Number -> int
    std::cout << b;
}

// 4. Перегрузка оператора () — функциональный объект.
struct Less {
    bool operator()(int a, int b) const { return a < b; }
};

void example_functor() {
    Less cmp;
    std::cout << cmp(2, 5);   // cmp.operator()(2, 5), true
}
