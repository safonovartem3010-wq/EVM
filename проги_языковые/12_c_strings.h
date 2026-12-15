#pragma once
#include <string.h>
#include <stdlib.h>

// Прототипы функций языка C (уже объявлены в string.h):
// size_t strlen(const char *s);                         // Длина без '\0'
// char *strcpy(char *dest, const char *src);             // Копирование
// char *strcat(char *dest, const char *src);             // Дописывание
// int strcmp(const char *s1, const char *s2);            // Сравнение: <0, 0, >0
// char *strstr(const char *s, const char *sub);          // Поиск подстроки
// char *strchr(const char *s, int c);                    // Поиск символа
// char *strdup(const char *s);                           // Копия в динамической памяти (POSIX/C23)
// int strncmp(const char *s1, const char *s2, size_t n);  // Сравнение до n символов
// char *strncpy(char *dest, const char *src, size_t n);  // Копирование до n символов
// char *strncat(char *dest, const char *src, size_t n);  // Дописывание до n символов
// char *strtok(char *s, const char *delim);              // Разбиение на слова

inline void example_strings() {
    char s[20] = "cat";
    char a[] = "dog";
    size_t n = strlen(s);      // 3
    strcat(s, a);             // "catdog"
    char *p = strstr(s, a);    // Адрес начала "dog"
    // Для strcpy и strcat нужен достаточный размер назначения.
    // strncpy не всегда дописывает '\0'. Копию strdup освобождаем free.
}
