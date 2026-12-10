#include "bigops.h"
#include <string.h>
#include <stdio.h>

int bigops_mul(const BigInt *a, const BigInt *b, BigInt *result) {
    int temp[MAX_DIGITS * 2] = {0}; 
    
    for (int i = 0; i < a->length; i++) {
        long long carry = 0; 
        for (int j = 0; j < b->length || carry; j++) {
            long long b_digit = (j < b->length) ? b->digits[j] : 0;
            long long cur = temp[i + j] + (long long)a->digits[i] * b_digit + carry;
            temp[i + j] = cur % 10;
            carry = cur / 10;
        }
    }
    
    int len = a->length + b->length;
    while (len > 1 && temp[len - 1] == 0) len--;
    
    if (len > MAX_DIGITS) return -1; 
    
    bigint_init(result, 0); // <--- ЗДЕСЬ BIGINT
    for (int i = 0; i < len; i++) {
        result->digits[i] = temp[i];
    }
    result->length = len;

    return 0;
}

int bigops_div_short(const BigInt *a, int divisor, BigInt *result, int *remainder) {
    if (divisor <= 0) {
        if (remainder) *remainder = 0;
        return -1;
    }

    BigInt t;
    bigint_init(&t, 0);
    long long rem = 0;

    for (int i = a->length - 1; i >= 0; i--) {
        long long cur = rem * 10LL + a->digits[i];
        t.digits[i] = (int)(cur / divisor);
        rem = cur % divisor;
    }

    t.length = a->length;
    while (t.length > 1 && t.digits[t.length - 1] == 0) {
        t.length--;
    }

    *result = t;
    if (remainder) *remainder = (int)rem;
    return 0;
}
