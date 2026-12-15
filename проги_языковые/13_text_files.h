#pragma once
#include <stdio.h>

// Прототипы из stdio.h:
// FILE *fopen(const char *filename, const char *mode);
// int fprintf(FILE *stream, const char *format, ...);
// int fscanf(FILE *stream, const char *format, ...);
// char *fgets(char *str, int num, FILE *stream);
// int fputs(const char *str, FILE *stream);
// int fclose(FILE *stream);
// int feof(FILE *stream);    // Признак конца файла
// int ferror(FILE *stream);  // Признак ошибки

// r — чтение, w — запись, a — дописывание.
// r+, w+, a+ — чтение и запись.
inline void example_read() {
    FILE *f = fopen("input.txt", "r");
    if (!f) return;
    int x;
    while (fscanf(f, "%d", &x) == 1) printf("%d\n", x);
    fclose(f);
}

inline void example_write() {
    FILE *f = fopen("output.txt", "w");
    if (!f) return;
    fprintf(f, "%d\n", 5);
    fputs("abc\n", f);
    fclose(f);
}

// Чтение строки: char s[100]; fgets(s, 100, f);
