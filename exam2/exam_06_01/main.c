#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define ERROR 1

static int read_size(int *n);
static int read_int(int *value, int *sep);
static int read_matrix(int *dst, int n);
static void multiply(const int *a, const int *b, long long *c, int n);
static void print_matrix(const long long *c, int n);

int main(void) {
    int rc = SUCCESS;
    int n = 0;
    int *a = NULL;
    int *b = NULL;
    long long *c = NULL;

    rc = read_size(&n);
    if (rc == SUCCESS) {
        size_t sz = (size_t)n * (size_t)n;
        a = malloc(sz * sizeof(int));
        b = malloc(sz * sizeof(int));
        c = malloc(sz * sizeof(long long));
        if (a == NULL || b == NULL || c == NULL) {
            rc = ERROR;
        }
    }
    if (rc == SUCCESS) {
        rc = read_matrix(a, n);
    }
    if (rc == SUCCESS) {
        rc = read_matrix(b, n);
    }
    if (rc == SUCCESS) {
        multiply(a, b, c, n);
        print_matrix(c, n);
    } else {
        printf("n/a");
    }
    free(a);
    free(b);
    free(c);
    return rc;
}

/* Reads one integer character by character.
 * On return *sep holds the character that stopped the number
 * (the first char right after the last digit): ' ', '\n', EOF, etc.
 * Fails if there is no digit at the current position. */
static int read_int(int *value, int *sep) {
    long long v = 0;
    int digits = 0;
    int sign = 1;
    int ch = getchar();

    if (ch == '-') {
        sign = -1;
        ch = getchar();
    } else if (ch == '+') {
        sign = 1;
        ch = getchar();
    }
    
    while (ch >= '0' && ch <= '9') {
        v = v * 10 + (ch - '0');
        printf("Current v -> %lld\n", v);
        ++digits;
        ch = getchar();
    }
    *sep = ch;
    if (digits == 0) {
        return ERROR;
    }
    *value = (int)(sign * v);
    return SUCCESS;
}

static int read_size(int *n) {
    int rc = SUCCESS;
    int sep = 0;
    if (read_int(n, &sep) != SUCCESS || sep != '\n' || *n < 1) {
        rc = ERROR;
    }
    return rc;
}

/* Reads an n x n matrix, one line per row:
 * elements are separated by exactly one space, and every row
 * must end with exactly one '\n' right after its last number. */
static int read_matrix(int *dst, int n) {
    int rc = SUCCESS;
    for (int i = 0; i < n && rc == SUCCESS; ++i) {
        for (int j = 0; j < n && rc == SUCCESS; ++j) {
            int sep = 0;
            if (read_int(&dst[(size_t)i * n + j], &sep) != SUCCESS) {
                rc = ERROR;
            } else if (j + 1 < n) {
                if (sep != ' ') {
                    rc = ERROR;
                }
            } else if (sep != '\n' && sep != EOF) {
                rc = ERROR;
            }
        }
    }
    return rc;
}

static void multiply(const int *a, const int *b, long long *c, int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            long long sum = 0;
            for (int k = 0; k < n; ++k) {
                sum += (long long)a[(size_t)i * n + k] * b[(size_t)k * n + j];
            }
            c[(size_t)i * n + j] = sum;
        }
    }
}

static void print_matrix(const long long *c, int n) {
    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            printf("\n");
        }
        for (int j = 0; j < n; ++j) {
            if (j > 0) {
                printf(" ");
            }
            printf("%lld", c[(size_t)i * n + j]);
        }
    }
}
