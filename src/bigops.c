#include "bigops.h"

BigInt bigint_add(const BigInt *a, const BigInt *b) {
    BigInt res;
    bigint_init(&res, 0);
    int carry = 0;
    int max_len = (a->length > b->length) ? a->length : b->length;
    
    for (int i = 0; i < max_len || carry; i++) {
        int sum = carry;
        if (i < a->length) sum += a->digits[i];
        if (i < b->length) sum += b->digits[i];
        res.digits[res.length++] = sum % 10;
        carry = sum / 10;
    }
    return res;
}

BigInt bigint_sub(const BigInt *a, const BigInt *b) { // a >= b
    BigInt res;
    bigint_init(&res, 0);
    int borrow = 0;
    for (int i = 0; i < a->length; i++) {
        int diff = a->digits[i] - borrow - (i < b->length ? b->digits[i] : 0);
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        res.digits[res.length++] = diff;
    }
    while (res.length > 1 && res.digits[res.length - 1] == 0) res.length--;
    return res;
}

BigInt bigint_mul(const BigInt *a, const BigInt *b) {
    BigInt res;
    bigint_init(&res, 0);
    res.length = a->length + b->length;
    
    for (int i = 0; i < a->length; i++) {
        int carry = 0;
        for (int j = 0; j < b->length || carry; j++) {
            int cur = res.digits[i + j] + a->digits[i] * (j < b->length ? b->digits[j] : 0) + carry;
            res.digits[i + j] = cur % 10;
            carry = cur / 10;
        }
    }
    while (res.length > 1 && res.digits[res.length - 1] == 0) res.length--;
    return res;
}

BigInt bigint_div_small(const BigInt *a, int divisor, int *remainder) {
    BigInt res;
    bigint_init(&res, 0);
    res.length = a->length;
    int rem = 0;
    for (int i = a->length - 1; i >= 0; i--) {
        int cur = rem * 10 + a->digits[i];
        res.digits[i] = cur / divisor;
        rem = cur % divisor;
    }
    if (remainder) *remainder = rem;
    while (res.length > 1 && res.digits[res.length - 1] == 0) res.length--;
    return res;
}