#include <stdio.h>
#define NMAX 10

int getc_int(int *val, int *sep);
int input(int *a, int *n);
void output(int *a, int n);
int max(int *a, int n);
int min(int *a, int n);
double mean(int *a, int n);
double variance(int *a, int n);

void output_result(int max_v, int min_v, double mean_v, double variance_v);

int main() {
    int n, data[NMAX];
    if (input(data, &n)) {
        output(data, n);
        output_result(max(data, n), min(data, n), mean(data, n),
                      variance(data, n));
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

void output(int *a, int n) {
    for (int i = 0; i < n; i++) {
        if (i) printf(" ");
        printf("%d", a[i]);
    }
    printf("\n");
}

int max(int *a, int n) {
    int m = a[0];
    for (int i = 1; i < n; i++)
        if (a[i] > m) m = a[i];
    return m;
}

int min(int *a, int n) {
    int m = a[0];
    for (int i = 1; i < n; i++)
        if (a[i] < m) m = a[i];
    return m;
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

void output_result(int max_v, int min_v, double mean_v, double variance_v) {
    printf("%d %d %.6f %.6f", max_v, min_v, mean_v, variance_v);
}
