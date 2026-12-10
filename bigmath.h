#ifndef BIGMATH_H
#define BIGMATH_H

#include "bignum.h"

int  bigmath_factorial(unsigned n, BigInt *result);
int  bigmath_fib(unsigned n, BigInt *result);
void bigmath_print_long(const BigInt *num, FILE *f);

#endif
