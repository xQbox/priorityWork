#include <stdio.h>

#define LEN 100

int getc_int(int *val, int *sep);
int read_line_digits(int *buf, int *len, int *ended);
int input(int *b1, int *l1, int *b2, int *l2);
int value_geq(int *b1, int l1, int *b2, int l2);
void output(int *a, int len);
void sum(int *buff1, int len1, int *buff2, int len2, int *result,
         int *result_length);
void sub(int *buff1, int len1, int *buff2, int len2, int *result,
         int *result_length);

/*
    Беззнаковая целочисленная длинная арифметика
    с использованием массивов.
    Ввод:
     * 2 длинных числа в виде массивов до 100 элементов.
     * В один элемент массива нельзя вводить число > 9.
    Вывод:
     * Результат сложения и разности чисел-массивов.
*/
int main() {
    int b1[LEN], b2[LEN], l1, l2, res[LEN + 1], rl;
    if (input(b1, &l1, b2, &l2)) {
        sum(b1, l1, b2, l2, res, &rl);
        output(res, rl);
        printf("\n");
        if (value_geq(b1, l1, b2, l2)) {
            sub(b1, l1, b2, l2, res, &rl);
            output(res, rl);
        } else {
            printf("n/a");
        }
    } else {
        printf("n/a");
    }
    return 0;
}

/* Читает целое число и символ-разделитель, следующий за ним. */
int getc_int(int *val, int *sep) {
    int c = getchar(), sign = 1, digits = 0, v = 0;
    if (c == '-') {
        sign = -1;
        c = getchar();
    } else if (c == '+') {
        c = getchar();
    }
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = getchar();
        digits++;
    }
    *val = v * sign;
    *sep = c;
    return digits > 0;
}

/* Читает строку десятичных цифр (0..9), разделённых пробелами. */
int read_line_digits(int *buf, int *len, int *ended) {
    int sep = EOF, ok = 1, i = 0, go = 1;
    while (go) {
        ok = getc_int(buf + i, &sep) && buf[i] >= 0 && buf[i] <= 9;
        if (!ok)
            go = 0;
        else {
            i++;
            if (sep != ' ') go = 0;
        }
    }
    *len = i;
    *ended = (sep == '\n');
    return ok && i >= 1 && i <= LEN;
}

int input(int *b1, int *l1, int *b2, int *l2) {
    int ok, e1, e2;
    ok = read_line_digits(b1, l1, &e1) && e1 == 1;
    if (ok) ok = read_line_digits(b2, l2, &e2);
    return ok;
}

/* 1, если число b1 не меньше числа b2 (сравнение по значению). */
int value_geq(int *b1, int l1, int *b2, int l2) {
    int s1 = 0, s2 = 0, n1, n2, i = 0, r;
    while (s1 < l1 - 1 && b1[s1] == 0) s1++;
    while (s2 < l2 - 1 && b2[s2] == 0) s2++;
    n1 = l1 - s1;
    n2 = l2 - s2;
    if (n1 != n2)
        r = n1 > n2;
    else {
        while (i < n1 && b1[s1 + i] == b2[s2 + i]) i++;
        r = (i == n1) ? 1 : (b1[s1 + i] > b2[s2 + i]);
    }
    return r;
}

/* Печатает число без незначащих ведущих нулей. */
void output(int *a, int len) {
    int start = 0;
    while (start < len - 1 && a[start] == 0) start++;
    for (int i = start; i < len; i++) {
        if (i > start) printf(" ");
        printf("%d", a[i]);
    }
}

void sum(int *buff1, int len1, int *buff2, int len2, int *result,
         int *result_length) {
    int i = len1 - 1, j = len2 - 1, k = 0, carry = 0, tmp[LEN + 1];
    while (i >= 0 || j >= 0 || carry) {
        int d = carry;
        if (i >= 0) d += buff1[i--];
        if (j >= 0) d += buff2[j--];
        tmp[k++] = d % 10;
        carry = d / 10;
    }
    for (int t = 0; t < k; t++) result[t] = tmp[k - 1 - t];
    *result_length = k;
}

void sub(int *buff1, int len1, int *buff2, int len2, int *result,
         int *result_length) {
    int i = len1 - 1, j = len2 - 1, k = 0, borrow = 0, tmp[LEN];
    while (i >= 0) {
        int d = buff1[i] - borrow - (j >= 0 ? buff2[j] : 0);
        if (d < 0) {
            d += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        tmp[k++] = d;
        i--;
        j--;
    }
    for (int t = 0; t < k; t++) result[t] = tmp[k - 1 - t];
    *result_length = k;
}
