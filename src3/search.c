/*
    Search module for the desired value from data array.

    Returned value must be:
        - "even"
        - ">= mean"
        - "<= mean + 3 * sqrt(variance)"
        - "!= 0"

        OR

        0
*/

#include <math.h>
#include <stdio.h>
#define NMAX 30

int getc_int(int *val, int *sep);
int input(int *a, int *n);
double mean(int *a, int n);
double variance(int *a, int n);
int search(int *a, int n);

int main() {
    int n, data[NMAX];
    if (input(data, &n))
        printf("%d", search(data, n));
    else
        printf("n/a");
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

int input(int *a, int *n) {
    int sep, ok, i = 0;
    ok = getc_int(n, &sep) && sep == '\n' && *n >= 1 && *n <= NMAX;
    while (ok && i < *n) {
        ok = getc_int(a + i, &sep);
        if (ok) {
            if (i < *n - 1)
                ok = (sep == ' ');
            else
                ok = (sep == '\n' || sep == EOF);
        }
        i++;
    }
    return ok;
}

double mean(int *a, int n) {
    double s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    return s / n;
}

double variance(int *a, int n) {
    double m = mean(a, n), s = 0;
    for (int i = 0; i < n; i++) s += (a[i] - m) * (a[i] - m);
    return s / n;
}

int search(int *a, int n) {
    double m = mean(a, n), up = m + 3 * sqrt(variance(a, n));
    int i = 0, found = 0, res = 0;
    while (!found && i < n) {
        if (a[i] % 2 == 0 && a[i] >= m && a[i] <= up && a[i] != 0) {
            res = a[i];
            found = 1;
        }
        i++;
    }
    return res;
}
