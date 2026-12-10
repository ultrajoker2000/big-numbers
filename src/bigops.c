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
    if (divisor == 0) {
        bigint_init(result, 0); // <--- ЗДЕСЬ BIGINT
        if (remainder) *remainder = 0;
        return -1; 
    }

    long long rem = 0; 
    int len = a->length;
    bigint_init(result, 0); // <--- ЗДЕСЬ BIGINT
    
    for (int i = len - 1; i >= 0; i--) {
        long long cur = rem * 10LL + a->digits[i];
        result->digits[i] = cur / divisor;
        rem = cur % divisor;
    }
    
    result->length = len;
    while (result->length > 1 && result->digits[result->length - 1] == 0) {
        result->length--;
    }
    
    if (remainder) *remainder = (int)rem;
    return 0; 
}
