#include <omp.h>
#include <stdio.h>

// Прототипы из omp.h:
// int omp_get_thread_num(void);
// int omp_get_num_threads(void);
// void omp_set_num_threads(int n);
// double omp_get_wtime(void);
// void omp_init_lock(omp_lock_t *lock);
// void omp_set_lock(omp_lock_t *lock);
// void omp_unset_lock(omp_lock_t *lock);
// void omp_destroy_lock(omp_lock_t *lock);

void parallel_example() {
    #pragma omp parallel num_threads(4)
    {
        printf("%d\n", omp_get_thread_num());
    }
}

void sections_example() {
    #pragma omp parallel sections
    {
        #pragma omp section
        { puts("Первая секция"); }
        #pragma omp section
        { puts("Вторая секция"); }
    }
}

int sum(int *a, int n) {
    int s = 0;
    #pragma omp parallel for reduction(+:s) schedule(static)
    for (int i = 0; i < n; i++) s += a[i];
    return s;
}

// shared(x) — общая переменная; private(x) — личная;
// firstprivate(x) — личная с исходным значением.
// schedule(dynamic) — динамическая выдача итераций.
// #pragma omp critical — один поток в блоке.
// #pragma omp atomic — атомарная операция.
// #pragma omp barrier — ожидание всех потоков.
// #pragma omp single — один из потоков.
// #pragma omp master — главный поток.
// #pragma omp task — отдельное задание.
// #pragma omp taskwait — ожидание дочерних заданий.
