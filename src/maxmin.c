#include <ctype.h>
#include <limits.h>
#include <stdio.h>

int read_integer(int* value);
int read_next_integer(int* value);
int input_finished(void);
void maxmin(int prob1, int prob2, int prob3, int* max, int* min);

/* Find the maximum and minimum probabilities. */
int main(void) {
    int x, y, z;
    int max, min;
    int valid = read_integer(&x);

    if (valid) valid = read_next_integer(&y);
    if (valid) valid = read_next_integer(&z);
    if (valid) valid = input_finished();
    if (valid) {
        maxmin(x, y, z, &max, &min);
        printf("%d %d", max, min);
    } else {
        printf("n/a");
    }

    return 0;
}

int read_integer(int* value) {
    int symbol = getchar();
    unsigned int magnitude = 0;
    unsigned int limit = INT_MAX;
    int sign = 1;
    int has_digit = 0;
    int valid = 1;

    if (symbol == '-' || symbol == '+') {
        if (symbol == '-') {
            sign = -1;
            limit = (unsigned int)INT_MAX + 1U;
        }
        symbol = getchar();
    }
    while (valid && symbol >= '0' && symbol <= '9') {
        unsigned int digit = (unsigned int)(symbol - '0');
        if (magnitude > (limit - digit) / 10U) {
            valid = 0;
        } else {
            magnitude = magnitude * 10U + digit;
            has_digit = 1;
            symbol = getchar();
        }
    }
    if (valid) valid = has_digit;
    if (valid && symbol != EOF) valid = ungetc(symbol, stdin) != EOF;
    if (valid) {
        if (sign < 0 && magnitude == (unsigned int)INT_MAX + 1U) {
            *value = INT_MIN;
        } else {
            *value = sign * (int)magnitude;
        }
    }

    return valid;
}

int read_next_integer(int* value) {
    int separator = getchar();
    int valid = separator == ' ';

    if (valid) valid = read_integer(value);

    return valid;
}

int input_finished(void) {
    int symbol = getchar();
    int valid = 1;

    while (symbol != EOF && isspace(symbol)) symbol = getchar();
    if (symbol != EOF) valid = 0;

    return valid;
}

/* This function must be kept! (Your AI) */
/* But errors and bugs must be fixed. */
void maxmin(int prob1, int prob2, int prob3, int* max, int* min) {
    *max = prob1;
    *min = prob1;

    if (prob2 > *max) *max = prob2;
    if (prob2 < *min) *min = prob2;
    if (prob3 > *max) *max = prob3;
    if (prob3 < *min) *min = prob3;
}
