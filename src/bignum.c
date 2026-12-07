#include <string.h>
#include "bignum.h"

void bigint_init(BigInt *num, int value) {
    memset(num->digits, 0, sizeof(num->digits));
    num->length = 0;
    if (value == 0) {
        num->length = 1;
        num->digits[0] = 0;
        return;
    }
    while (value > 0) {
        num->digits[num->length++] = value % 10;
        value /= 10;
    }
}

void bigint_from_str(BigInt *num, const char *str) {
    memset(num->digits, 0, sizeof(num->digits));
    num->length = strlen(str);
    for (int i = 0; i < num->length; i++) {
        num->digits[i] = str[num->length - 1 - i] - '0';
    }
    while (num->length > 1 && num->digits[num->length - 1] == 0) {
        num->length--;
    }
}

void bigint_print(const BigInt *num, FILE *f) {
    for (int i = num->length - 1; i >= 0; i--) {
        fprintf(f, "%d", num->digits[i]);
    }
    fprintf(f, "\n");
}