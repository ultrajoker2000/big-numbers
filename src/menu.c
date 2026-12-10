// menu.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/menu.h"
#include "include/bignum.h"
#include "include/bigops.h"
#include "include/bigmath.h"

static BigInt nums[MAX_NUMBERS];
static int nums_count = 0;

static int equals_ull(const BigInt *r, unsigned long long v) {
    char buf[32];
    BigInt e;
    sprintf(buf, "%llu", v);
    bigint_from_str(&e, buf);
    return bigint_cmp(r, &e) == 0;
}

static int ask_int(const char *prompt, int *x) {
    char line[64];
    printf("%s", prompt);
    if (!fgets(line, sizeof line, stdin)) return 0;
    return sscanf(line, "%d", x) == 1;
}

TestReport run_selftest(void) {
    TestReport t = {0};
    BigInt a, b, r, q;
    int rem;

    srand(12345);
    t.pairs = 200;
    for (int i = 0; i < t.pairs; i++) {
        unsigned long long x = rand() % 1000001;
        unsigned long long y = rand() % 1000000 + 1;
        char sx[32], sy[32];
        sprintf(sx, "%llu", x);
        sprintf(sy, "%llu", y);
        bigint_from_str(&a, sx);
        bigint_from_str(&b, sy);

        if (bigint_add(&a, &b, &r) != 0 || !equals_ull(&r, x + y)) t.errors++;

        if (x >= y) { bigint_sub(&a, &b, &r); if (!equals_ull(&r, x - y)) t.errors++; }
        else        { bigint_sub(&b, &a, &r); if (!equals_ull(&r, y - x)) t.errors++; }

        if (bigops_mul(&a, &b, &r) != 0 || !equals_ull(&r, x * y)) t.errors++;

        if (bigops_div_short(&a, (int)y, &q, &rem) != 0 ||
            !equals_ull(&q, x / y) || (unsigned long long)rem != x % y) t.errors++;
    }

    BigInt f20, f19;
    bigmath_factorial(20, &f20);
    bigmath_factorial(19, &f19);
    t.div_ok = (bigops_div_short(&f20, 20, &q, &rem) == 0 &&
                rem == 0 && bigint_cmp(&q, &f19) == 0);

    BigInt fib, expected;
    bigmath_fib(100, &fib);
    bigint_from_str(&expected, "354224848179261915075");
    t.fib_ok = (bigint_cmp(&fib, &expected) == 0);

    BigInt f100;
    bigmath_factorial(100, &f100);
    t.fact_len = f100.length;
    while (t.fact_zeros < f100.length && f100.digits[t.fact_zeros] == 0) t.fact_zeros++;

    return t;
}

void print_test_report(const TestReport *t, FILE *out) {
    fprintf(out, "проверка + - * / на %d парах: ошибок %d\n", t->pairs, t->errors);
    if (t->div_ok) fprintf(out, "проверка: 20! / 19! = 20\n");
    else           fprintf(out, "проверка 20! / 19!: ОШИБКА\n");
    fprintf(out, "Фибоначчи(100): %s\n", t->fib_ok ? "верно" : "ОШИБКА");
    fprintf(out, "100!: %d цифр (ожидается 158), нулей в конце %d (ожидается 24)\n",
            t->fact_len, t->fact_zeros);
}

static void write_report(FILE *out) {
    BigInt r;
    BigInt tmp[MAX_NUMBERS];
    int cnt = bigint_read_file("numbers.txt", tmp, MAX_NUMBERS);
    if (cnt < 0) cnt = 0;
    fprintf(out, "чисел в numbers.txt: %d\n", cnt);

    if (bigmath_factorial(50, &r) == 0) {
        fprintf(out, "50! = ");
        bigmath_print_long(&r, out);
    }
    if (bigmath_fib(100, &r) == 0) {
        fprintf(out, "Фибоначчи(100) = ");
        bigint_print(&r, out);
    }
    TestReport t = run_selftest();
    print_test_report(&t, out);
}

static void act_read(void) {
    nums_count = bigint_read_file("numbers.txt", nums, MAX_NUMBERS);
    if (nums_count < 0) {
        nums_count = 0;
        printf("не удалось прочитать numbers.txt (нет файла или в нём нет чисел)\n");
        return;
    }
    printf("чисел в numbers.txt: %d\n", nums_count);
    for (int i = 0; i < nums_count; i++) {
        printf("  %d: ", i + 1);
        bigint_print(&nums[i], stdout);
    }
}

static void act_arith(void) {
    BigInt r;
    if (nums_count < 2) { printf("нужно минимум два числа: сначала пункт 1\n"); return; }

    if (bigint_add(&nums[0], &nums[1], &r) == 0) {
        printf("первое + второе = "); bigint_print(&r, stdout);
    } else printf("сумма не помещается в %d цифр\n", MAX_DIGITS);

    if (bigint_cmp(&nums[0], &nums[1]) >= 0) {
        bigint_sub(&nums[0], &nums[1], &r);
        printf("первое - второе = "); bigint_print(&r, stdout);
    } else {
        bigint_sub(&nums[1], &nums[0], &r);
        printf("второе - первое = "); bigint_print(&r, stdout);
    }

    if (bigops_mul(&nums[0], &nums[1], &r) == 0) {
        printf("первое * второе = "); bigint_print(&r, stdout);
    } else printf("произведение не помещается в %d цифр\n", MAX_DIGITS);
}

static void act_div(void) {
    BigInt q;
    int d, rem;
    if (nums_count < 1) { printf("сначала прочитайте числа (пункт 1)\n"); return; }
    if (!ask_int("делитель (> 0): ", &d) || bigops_div_short(&nums[0], d, &q, &rem) != 0) {
        printf("неверный делитель\n");
        return;
    }
    printf("частное = "); bigint_print(&q, stdout);
    printf("остаток = %d\n", rem);
}

static void act_fact(void) {
    BigInt r;
    int n;
    if (!ask_int("n (0..100): ", &n) || n < 0 || bigmath_factorial((unsigned)n, &r) != 0) {
        printf("неверное n\n");
        return;
    }
    printf("%d! = ", n);
    bigmath_print_long(&r, stdout);
}

static void act_fib(void) {
    BigInt r;
    int n;
    if (!ask_int("n: ", &n) || n < 0) { printf("неверное n\n"); return; }
    if (bigmath_fib((unsigned)n, &r) != 0) {
        printf("число слишком длинное (больше %d цифр)\n", MAX_DIGITS);
        return;
    }
    printf("Фибоначчи(%d) = ", n);
    bigmath_print_long(&r, stdout);
}

static void act_test(void) {
    TestReport t = run_selftest();
    print_test_report(&t, stdout);
}

static void act_report(void) {
    FILE *f = fopen("out.txt", "w");
    if (!f) { printf("не удалось открыть out.txt\n"); return; }
    write_report(f);
    fclose(f);
    printf("отчёт записан в out.txt\n");
}

typedef struct {
    int key;
    const char *title;
    void (*action)(void);
} MenuItem;

static const MenuItem items[] = {
    {1, "Прочитать numbers.txt",                 act_read},
    {2, "Сложение, вычитание, умножение (1-е и 2-е число)", act_arith},
    {3, "Деление 1-го числа на короткое",        act_div},
    {4, "Факториал n!",                          act_fact},
    {5, "Число Фибоначчи",                       act_fib},
    {6, "Проверка на маленьких числах",          act_test},
    {7, "Записать отчёт в out.txt",              act_report},
};

void menu_run(void) {
    const int n_items = (int)(sizeof(items) / sizeof(items[0]));
    char line[64];

    for (;;) {
        printf("\n");
        for (int i = 0; i < n_items; i++)
            printf("%d. %s\n", items[i].key, items[i].title);
        printf("0. Выход\n> ");

        if (!fgets(line, sizeof line, stdin)) return;
        int key = atoi(line);
        if (key == 0 && line[0] == '0') return;

        int found = 0;
        for (int i = 0; i < n_items; i++) {
            if (items[i].key == key) { items[i].action(); found = 1; break; }
        }
        if (!found) printf("нет такого пункта\n");
    }
}