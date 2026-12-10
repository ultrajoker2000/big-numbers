#include "bigmath.h"
#include "bigops.h"

int bigmath_factorial(unsigned n, BigInt *result) {
    if (n > 100) return -1;

    BigInt res, k;
    bigint_init(&res, 1);
    for (unsigned i = 2; i <= n; i++) {
        bigint_init(&k, (int)i);
        if (bigops_mul(&res, &k, &res) != 0) return -1;
    }
    *result = res;
    return 0;
}

int bigmath_fib(unsigned n, BigInt *result) {
    BigInt a, b, t;
    bigint_init(&a, 0);   // F(0)
    bigint_init(&b, 1);   // F(1)
    for (unsigned i = 0; i < n; i++) {
        if (bigint_add(&a, &b, &t) != 0) return -1;
        a = b;
        b = t;
    }
    *result = a;
    return 0;
}

void bigmath_print_long(const BigInt *num, FILE *f) {
    bigint_print(num, f);
    fprintf(f, "длина: %d цифр\n", num->length);
}