#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define ERROR 1

static int read_size(int *n);
static int read_ints(int *dst, size_t count);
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
        rc = read_ints(a, (size_t)n * (size_t)n);
    }
    if (rc == SUCCESS) {
        rc = read_ints(b, (size_t)n * (size_t)n);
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

static int read_size(int *n) {
    int rc = SUCCESS;
    if (scanf("%d", n) != 1 || *n < 1) {
        rc = ERROR;
    }
    return rc;
}

static int read_ints(int *dst, size_t count) {
    int rc = SUCCESS;
    for (size_t i = 0; i < count && rc == SUCCESS; ++i) {
        if (scanf("%d", &dst[i]) != 1) {
            rc = ERROR;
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
