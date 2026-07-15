#include "data_io.h"

#include <stdio.h>
#include <stdlib.h>

int read_size(int *n) {
    int rc = SUCCESS;
    if (scanf("%d", n) != 1 || *n <= 0) {
        rc = ERROR;
    }
    return rc;
}

int create_data(double **data, int n) {
    int rc = SUCCESS;
    double *p = malloc(sizeof(double) * n);
    if (p == NULL) {
        rc = ERROR;
    } else {
        *data = p;
    }
    return rc;
}

int free_data(void *p) {
    int rc = SUCCESS;
    if (p == NULL) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        free(p);
    }
    return rc;
}

void input(double *data, int n) {
    for (int i = 0; i < n; ++i) {
        if (scanf("%lf", &data[i]) != 1) {
            data[i] = 0;
        }
    }
}

void output(double *data, int n) {
    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            printf(" ");
        }
        printf("%.2lf", data[i]);
    }
}
