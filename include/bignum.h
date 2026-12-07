#ifndef BIGNUM_H
#define BIGNUM_H

#include <stdio.h>

#define MAX_DIGITS 500

typedef struct {
    int digits[MAX_DIGITS];
    int length;
} BigInt;

void bigint_init(BigInt *num, int value);
void bigint_from_str(BigInt *num, const char *str);
void bigint_print(const BigInt *num, FILE *f);

#endif