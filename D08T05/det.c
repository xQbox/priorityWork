#include <stdio.h>
#include <stdlib.h>
#define SUCCESS 0
#define ERROR 1

int end_of_file(int mode);
int read_iarray(int *a, int n, int m);
int read_darray(double *a, int n, int m);
int read_dmatrix(double **matrix, int rows, int cols);
int alloc_dmatrix(double ***matrix, int rows, int cols);
void free_dmatrix(double **matrix, int rows);
void get_minor(double **src, int n, int skip_row, int skip_col, double **dst);
double determinant(double **matrix, int n);
void print_det(double value);

int main() {
    double **matrix = NULL;
    int dims[2] = {0, 0};
    int rc = read_iarray(dims, 2, 0);
    if (rc == SUCCESS && (dims[0] <= 0 || dims[1] <= 0 || dims[0] != dims[1])) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        rc = alloc_dmatrix(&matrix, dims[0], dims[1]);
    }
    if (rc == SUCCESS) {
        rc = read_dmatrix(matrix, dims[0], dims[1]);
    }
    if (rc == SUCCESS) {
        print_det(determinant(matrix, dims[0]));
    } else {
        printf("n/a");
    }
    free_dmatrix(matrix, dims[0]);
    return rc;
}

int end_of_file(int mode) {
    int c = getchar();
    return mode == 0 ? !(c == '\n') : !(c == '\n' || feof(stdin));
}

int read_iarray(int *a, int n, int m) {
    int flag = SUCCESS;
    for (int i = 0; i < n && flag == SUCCESS; ++i) {
        if (scanf("%d", &a[i]) != 1) {
            flag = ERROR;
        }
    }
    if (flag == SUCCESS) {
        flag = end_of_file(m);
    }
    return flag;
}

int read_darray(double *a, int n, int m) {
    int flag = SUCCESS;
    for (int i = 0; i < n && flag == SUCCESS; ++i) {
        if (scanf("%lf", &a[i]) != 1) {
            flag = ERROR;
        }
    }
    if (flag == SUCCESS) {
        flag = end_of_file(m);
    }
    return flag;
}

int read_dmatrix(double **matrix, int rows, int cols) {
    int rc = SUCCESS;
    for (int i = 0; i < rows && rc == SUCCESS; ++i) {
        int mode = (i == rows - 1) ? 1 : 0;
        rc = read_darray(matrix[i], cols, mode);
    }
    return rc;
}

int alloc_dmatrix(double ***matrix, int rows, int cols) {
    int rc = SUCCESS;
    double **p = malloc(sizeof(double *) * rows);
    if (p == NULL) {
        rc = ERROR;
    }
    for (int i = 0; i < rows && rc == SUCCESS; ++i) {
        p[i] = malloc(sizeof(double) * cols);
        if (p[i] == NULL) {
            rc = ERROR;
            free_dmatrix(p, i);
        }
    }
    if (rc == SUCCESS) {
        *matrix = p;
    }
    return rc;
}

void free_dmatrix(double **matrix, int rows) {
    if (matrix != NULL) {
        for (int i = 0; i < rows; ++i) {
            free(matrix[i]);
        }
        free(matrix);
    }
}

void get_minor(double **src, int n, int skip_row, int skip_col, double **dst) {
    for (int i = 0; i < n - 1; ++i) {
        int si = (i < skip_row) ? i : i + 1;
        for (int j = 0; j < n - 1; ++j) {
            int sj = (j < skip_col) ? j : j + 1;
            dst[i][j] = src[si][sj];
        }
    }
}

double determinant(double **matrix, int n) {
    double result = 0.0;
    if (n == 1) {
        result = matrix[0][0];
    } else if (n == 2) {
        result = matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
    } else {
        double **minor = NULL;
        if (alloc_dmatrix(&minor, n - 1, n - 1) == SUCCESS) {
            int sign = 1;
            for (int j = 0; j < n; ++j) {
                get_minor(matrix, n, 0, j, minor);
                result += sign * matrix[0][j] * determinant(minor, n - 1);
                sign = -sign;
            }
            free_dmatrix(minor, n - 1);
        }
    }
    return result;
}

void print_det(double value) {
    double v = value;
    if (v < 0.5e-6 && v > -0.5e-6) {
        v = 0.0;
    }
    printf("%.6f", v);
}
