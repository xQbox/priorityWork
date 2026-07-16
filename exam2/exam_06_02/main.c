#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define ERROR 1

static int read_size(int *n);
static int read_int(int *value, int *sep);
static int read_matrix(int *dst, int n);
static void print_transposed(const int *a, int n);

int main(void) {
    int rc = SUCCESS;
    int n = 0;
    int *a = NULL;

    rc = read_size(&n);
    if (rc == SUCCESS) {
        size_t sz = (size_t)n * (size_t)n;
        a = malloc(sz * sizeof(int));
        if (a == NULL) {
            rc = ERROR;
        }
    }
    if (rc == SUCCESS) {
        rc = read_matrix(a, n);
    }
    if (rc == SUCCESS) {
        print_transposed(a, n);
    } else {
        printf("n/a");
    }
    free(a);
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

/* Prints the transpose: output row i is the original column i,
 * i.e. element (i, j) of the result is a[j][i] = a[j*n + i]. */
static void print_transposed(const int *a, int n) {
    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            printf("\n");
        }
        for (int j = 0; j < n; ++j) {
            if (j > 0) {
                printf(" ");
            }
            printf("%d", a[(size_t)j * n + i]);
        }
    }
}
