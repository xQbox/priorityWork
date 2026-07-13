#include <ctype.h>
#include <limits.h>
#include <stdio.h>

#define NMAX 10

int input(int* a, int* n);
void output(int* a, int n);
int max(int* a, int n);
int min(int* a, int n);
double mean(int* a, int n);
double variance(int* a, int n);
int read_integer(int* value);
int read_integer_after(int separator, int* value);
int input_finished(void);

void output_result(int max_v, int min_v, double mean_v, double variance_v);

int main(void) {
    int n, data[NMAX];
    int valid = input(data, &n);

    if (valid) {
        output(data, n);
        output_result(max(data, n), min(data, n), mean(data, n), variance(data, n));
    } else {
        printf("n/a");
    }

    return 0;
}

int input(int* a, int* n) {
    int i = 0;
    int valid = read_integer(n);

    if (valid) valid = *n > 0 && *n <= NMAX;
    while (valid && i < *n) {
        if (i == 0) {
            valid = read_integer_after('\n', a + i);
        } else {
            valid = read_integer_after(' ', a + i);
        }
        i++;
    }
    if (valid) valid = input_finished();

    return valid;
}

void output(int* a, int n) {
    for (int i = 0; i < n; i++) {
        if (i > 0) printf(" ");
        printf("%d", *(a + i));
    }
}

int max(int* a, int n) {
    int result = *a;

    for (int i = 1; i < n; i++) {
        if (*(a + i) > result) result = *(a + i);
    }

    return result;
}

int min(int* a, int n) {
    int result = *a;

    for (int i = 1; i < n; i++) {
        if (*(a + i) < result) result = *(a + i);
    }

    return result;
}

double mean(int* a, int n) {
    double result = 0.0;

    for (int i = 0; i < n; i++) result += *(a + i);
    result /= n;

    return result;
}

double variance(int* a, int n) {
    double result = 0.0;
    double mean_v = mean(a, n);

    for (int i = 0; i < n; i++) {
        double difference = *(a + i) - mean_v;
        result += difference * difference;
    }
    result /= n;

    return result;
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

int read_integer_after(int separator, int* value) {
    int actual_separator = getchar();
    int valid;

    if (separator == '\n' && actual_separator == '\r') {
        valid = getchar() == '\n';
    } else {
        valid = actual_separator == separator;
    }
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

void output_result(int max_v, int min_v, double mean_v, double variance_v) {
    printf("\n%d %d %.6f %.6f", max_v, min_v, mean_v, variance_v);
}
