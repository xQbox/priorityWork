#include <stdio.h>
#define N 10

int getc_int(int *val, int *sep);
int read_array(int *a);
void sort_array(int *a);
void print_array(int *a);

int main() {
    int a[N];
    if (read_array(a)) {
        sort_array(a);
        print_array(a);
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

int read_array(int *a) {
    int sep, ok = 1, i = 0;
    while (ok && i < N) {
        ok = getc_int(a + i, &sep);
        if (ok) {
            if (i < N - 1)
                ok = (sep == ' ');
            else
                ok = (sep == '\n' || sep == EOF);
        }
        i++;
    }
    return ok;
}

void sort_array(int *a) {
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - 1 - i; j++)
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
}

void print_array(int *a) {
    for (int i = 0; i < N; i++) {
        if (i) printf(" ");
        printf("%d", a[i]);
    }
}
