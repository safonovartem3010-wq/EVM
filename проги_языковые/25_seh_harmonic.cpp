#include <stdio.h>
#include <windows.h>
#include <excpt.h>

// Только Microsoft C/C++ под Windows (SEH).
// Фильтр: EXCEPTION_EXECUTE_HANDLER (1), EXCEPTION_CONTINUE_SEARCH (0),
// EXCEPTION_CONTINUE_EXECUTION (-1).
void seh_example() {
    __try {
        puts("A");
        __leave;
        puts("B");
    } __finally {
        puts("C");
    }
    puts("D"); // A, C, D
}

// Гармоническое среднее ненулевых целых чисел без if.
// f — уже открытый файл; n > 0, av != 0; результат приближённый.
// Предполагается аппаратное исключение при целочисленном делении на ноль.
// Это не гарантируется стандартом C/C++.
void harmonic(FILE *f) {
    double av = 0;
    int n = 0, x;
    int K = 1000000000;
    while (fscanf(f, "%d", &x) == 1) {
        __try {
            av += K / x;
            n++;
        } __except (GetExceptionCode() == EXCEPTION_INT_DIVIDE_BY_ZERO) {}
    }
    printf("%lf\n", K * (double)n / av);
}
