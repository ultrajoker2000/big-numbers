#ifndef MENU_H
#define MENU_H

#include <stdio.h>

typedef struct {
    int pairs;
    int errors;
    int div_ok;
    int fib_ok;
    int fact_len;
    int fact_zeros;
} TestReport;

TestReport run_selftest(void);
void print_test_report(const TestReport *t, FILE *out);
void menu_run(void);

#endif