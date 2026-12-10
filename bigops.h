#ifndef BIGOPS_H
#define BIGOPS_H

#include "bignum.h"

int bigops_mul(const BigInt *a, const BigInt *b, BigInt *result);

int bigops_div_short(const BigInt *a, int divisor, BigInt *result, int *remainder);

#endif
