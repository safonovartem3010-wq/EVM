#include <iostream>
#include <stdexcept>

double inv(double x) {
    if (x == 0) throw std::invalid_argument("Деление на ноль");
    return 1 / x;
}

void example() {
    try {
        std::cout << inv(0);
    } catch (const std::exception& e) {
        std::cout << e.what();
    } catch (...) {
        std::cout << "Неизвестное исключение";
    }
}
// throw; внутри catch — повторное возбуждение исключения.
