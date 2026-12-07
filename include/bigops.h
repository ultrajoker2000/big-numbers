#ifndef BIGOPS_H
#define BIGOPS_H

#include "bignum.h"

BigInt bigint_add(const BigInt *a, const BigInt *b);
BigInt bigint_sub(const BigInt *a, const BigInt *b);
BigInt bigint_mul(const BigInt *a, const BigInt *b);
BigInt bigint_div_small(const BigInt *a, int divisor, int *remainder);

#endif