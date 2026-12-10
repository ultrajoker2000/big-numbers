#ifndef BIGNUM_H
#define BIGNUM_H

#include <stdio.h>
#include <ctype.h>

#define MAX_DIGITS 500
#define MAX_NUMBERS 10

typedef struct {
    int digits[MAX_DIGITS];
    int length;
} BigInt;

void bigint_init(BigInt *num, int value);

// ИСПРАВЛЕНО: void на int (как просил напарник)
int bigint_from_str(BigInt *num, const char *str);

void bigint_print(const BigInt *num, FILE *f);

// Твои функции
void bigint_add(const BigInt *a, const BigInt *b, BigInt *result);
void bigint_sub(const BigInt *a, const BigInt *b, BigInt *result);

// ДОБАВЛЕНО: проверка условия a >= b
int bigint_cmp(const BigInt *a, const BigInt *b);

// ДОБАВЛЕНО: чтение из файла
int bigint_read_file(const char *filename, BigInt *nums, int max_count);

#endif