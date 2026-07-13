#include <stdio.h>
#define NMAX 10

int getc_int(int *val, int *sep);
int input(int *a, int *n, int *c);
void cyclic_shift(int *a, int n, int c);
void output(int *a, int n);

int main() {
    int a[NMAX], n, c;
    if (input(a, &n, &c)) {
        cyclic_shift(a, n, c);
        output(a, n);
    } else {
        printf("n/a");
    }
    return 0;
}

/* Читает целое число и символ-разделитель, следующий за ним. */
int getc_int(int *val, int *sep) {
    int ch = getchar(), sign = 1, digits = 0, v = 0;
    if (ch == '-') {
        sign = -1;
        ch = getchar();
    } else if (ch == '+') {
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9') {
        v = v * 10 + (ch - '0');
        ch = getchar();
        digits++;
    }
    *val = v * sign;
    *sep = ch;
    return digits > 0;
}

int input(int *a, int *n, int *c) {
    int sep, ok, i = 0;
    ok = getc_int(n, &sep) && sep == '\n' && *n >= 1 && *n <= NMAX;
    while (ok && i < *n) {
        ok = getc_int(a + i, &sep);
        if (ok) {
            if (i < *n - 1)
                ok = (sep == ' ');
            else
                ok = (sep == '\n');
        }
        i++;
    }
    if (ok) ok = getc_int(c, &sep) && (sep == '\n' || sep == EOF);
    return ok;
}

void cyclic_shift(int *a, int n, int c) {
    int tmp[NMAX];
    int k = ((c % n) + n) % n;
    for (int i = 0; i < n; i++) tmp[i] = a[(i + k) % n];
    for (int i = 0; i < n; i++) a[i] = tmp[i];
}

void output(int *a, int n) {
    for (int i = 0; i < n; i++) {
        if (i) printf(" ");
        printf("%d", a[i]);
    }
}
