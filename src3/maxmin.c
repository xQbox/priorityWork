#include <stdio.h>

int getc_int(int *val, int *sep);
void maxmin(int prob1, int prob2, int prob3, int *max, int *min);

/* Найди максимальную и минимальную вероятности. */
int main() {
    int x, y, z, s1, s2, s3, max, min, ok;
    ok = getc_int(&x, &s1) && s1 == ' ' && getc_int(&y, &s2) && s2 == ' ' &&
         getc_int(&z, &s3) && (s3 == '\n' || s3 == EOF);
    if (ok) {
        maxmin(x, y, z, &max, &min);
        printf("%d %d", max, min);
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

/* Эту функцию нужно сохранить! (Твой ИИ) */
/* Но ошибки и баги необходимо исправить. */
void maxmin(int prob1, int prob2, int prob3, int *max, int *min) {
    *max = *min = prob1;

    if (prob2 > *max) *max = prob2;
    if (prob2 < *min) *min = prob2;

    if (prob3 > *max) *max = prob3;
    if (prob3 < *min) *min = prob3;
}
