#pragma once
#include <stdio.h>

// Прототипы из stdio.h:
// FILE *fopen(const char *filename, const char *mode);
// size_t fread(void *ptr, size_t size, size_t count, FILE *stream);
// size_t fwrite(const void *ptr, size_t size, size_t count, FILE *stream);
// int fclose(FILE *stream);
// int fseek(FILE *stream, long offset, int origin);
// long ftell(FILE *stream);
// void rewind(FILE *stream);
// int fgetpos(FILE *stream, fpos_t *pos);
// int fsetpos(FILE *stream, const fpos_t *pos);
// int feof(FILE *stream);
// int ferror(FILE *stream);

// rb — чтение, wb — запись, ab — дописывание.
// rb+, wb+, ab+ — чтение и запись.
inline void example_binary() {
    int a[3] = {10, 20, 30};
    FILE *f = fopen("data.bin", "wb");
    if (!f) return;
    fwrite(a, sizeof(int), 3, f);
    fclose(f);

    f = fopen("data.bin", "rb");
    if (!f) return;
    size_t n = fread(a, sizeof(int), 3, f); // Число прочитанных элементов
    fclose(f);
}

// fseek(f, 2L * sizeof(int), SEEK_SET); // К третьему int
// SEEK_SET — начало, SEEK_CUR — текущая позиция, SEEK_END — конец.
