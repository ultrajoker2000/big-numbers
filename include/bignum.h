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

void bignum_init(BigInt *num, int value);
int bignum_from_str(BigInt *num, const char *str);
void bignum_print(const BigInt *num, FILE *f);
void bignum_add(const BigInt *a, const BigInt *b, BigInt *result);
void bignum_sub(const BigInt *a, const BigInt *b, BigInt *result);
int bignum_cmp(const BigInt *a, const BigInt *b); // Добавлена проверка a >= b
int bignum_read_file(const char *filename, BigInt *nums, int max_count);

#endif