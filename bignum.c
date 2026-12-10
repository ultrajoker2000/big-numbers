#include <string.h>
#include <ctype.h> 
#include "bignum.h"

void bigint_init(BigInt *num, int value) {
    memset(num->digits, 0, sizeof(num->digits));
    num->length = 0;
    
    if (value <= 0) {
        num->length = 1;
        num->digits[0] = 0;
        return;
    }
    while (value > 0) {
        num->digits[num->length++] = value % 10;
        value /= 10;
    }
}

int bigint_from_str(BigInt *num, const char *str) {
    if (!str) return -1; // Проверка на NULL
    
    memset(num->digits, 0, sizeof(num->digits));
    
    while (*str == ' ' || *str == '\t') str++;
    int len = strlen(str);
    while (len > 0 && (str[len-1] == '\n' || str[len-1] == '\r' || str[len-1] == ' ')) len--;
    
    if (len <= 0 || len > MAX_DIGITS) return -1;
    
    for (int i = 0; i < len; i++) {
        if (!isdigit((unsigned char)str[i])) return -1;
    }

    num->length = len;
    for (int i = 0; i < num->length; i++) {
        num->digits[i] = str[num->length - 1 - i] - '0';
    }
    while (num->length > 1 && num->digits[num->length - 1] == 0) {
        num->length--;
    }
    return 0; 
}

void bigint_print(const BigInt *num, FILE *f) {
    for (int i = num->length - 1; i >= 0; i--) {
        fprintf(f, "%d", num->digits[i]);
    }
    fprintf(f, "\n");
}

int bigint_add(const BigInt *a, const BigInt *b, BigInt *result) {
    BigInt t;
    int max_len = (a->length > b->length) ? a->length : b->length;
    int carry = 0, i;
    for (i = 0; i < max_len || carry; i++) {
        if (i >= MAX_DIGITS) return -1;
        int sum = carry;
        if (i < a->length) sum += a->digits[i];
        if (i < b->length) sum += b->digits[i];
        t.digits[i] = sum % 10;
        carry = sum / 10;
    }
    t.length = i;
    *result = t;
    return 0;
}


void bigint_sub(const BigInt *a, const BigInt *b, BigInt *result) {
    int borrow = 0;
    for (int i = 0; i < a->length; i++) {
        int diff = a->digits[i] - borrow;
        if (i < b->length) diff -= b->digits[i];
        if (diff < 0) { diff += 10; borrow = 1; } 
        else { borrow = 0; }
        result->digits[i] = diff;
    }
    result->length = a->length;
    while (result->length > 1 && result->digits[result->length - 1] == 0) {
        result->length--;
    }
}

int bigint_cmp(const BigInt *a, const BigInt *b) {
    if (a->length > b->length) return 1;
    if (a->length < b->length) return -1;
    for (int i = a->length - 1; i >= 0; i--) {
        if (a->digits[i] > b->digits[i]) return 1;
        if (a->digits[i] < b->digits[i]) return -1;
    }
    return 0;
}

int bigint_read_file(const char *filename, BigInt *nums, int max_count) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1;
    
    char line[1024];
    int count = 0;
    int line_num = 0;
    
    while (fgets(line, sizeof(line), f) && count < max_count) {
        line_num++;
        int is_empty = 1;
        for (int i = 0; line[i]; i++) {
            if (!isspace((unsigned char)line[i])) { is_empty = 0; break; }
        }
        if (is_empty) continue;
        
        if (bigint_from_str(&nums[count], line) == 0) {
            count++;
        } else {
            printf("Строка %d битая, пропущена.\n", line_num);
        }
    }
    fclose(f);
    return (count == 0) ? -1 : count;
}
