#pragma once

class Point {
    int x, y;
public:
    Point();                       // По умолчанию
    Point(int a, int b);           // С параметрами
    Point(const Point& other);     // Копирования
    Point(Point&& other);          // Перемещения
    ~Point();                      // Деструктор
};

// Пример определения:
// Point::Point() : x(0), y(0) {}
// Point::Point(int a, int b) : x(a), y(b) {}
// Point::Point(const Point& other) : x(other.x), y(other.y) {}
// Point::~Point() {}

// Point p; Point q(1, 2); Point r(q);
// Point *ptr = new Point(1, 2); delete ptr;
// Point *a = new Point[10]; delete[] a;
// int *b = new int[10](); delete[] b; // Массив нулей
