#include <stdio.h>
#include <stdlib.h>
#define SUCCESS 0
#define ERROR 1

int end_of_file(int mode);
int read_array(int *a, int n, int m);
int read_rows(int **matrix, int rows, int cols);
int first_type_alloc(int ***matrix, int row, int col);
void free_rows(int **matrix, int rows);
int read_full_matrix(int ***matrix, int *rows, int *cols);
void print_matrix(int **matrix, int rows, int cols);

void add(int **a, int **b, int rows, int cols, int **c);
void multiply(int **a, int ra, int ca, int **b, int cb, int **c);
void transpose_into(int **a, int rows, int cols, int **c);
int op_sum(void);
int op_mul(void);
int op_transpose(void);
int dispatch(int op);

int main() {
    int op = 0;
    int rc = read_array(&op, 1, 0);
    if (rc == SUCCESS) {
        rc = dispatch(op);
    }
    if (rc != SUCCESS) {
        printf("n/a");
    }
    return rc;
}

int dispatch(int op) {
    int rc = SUCCESS;
    if (op == 1) {
        rc = op_sum();
    } else if (op == 2) {
        rc = op_mul();
    } else if (op == 3) {
        rc = op_transpose();
    } else {
        rc = ERROR;
    }
    return rc;
}

int op_sum(void) {
    int **a = NULL;
    int **b = NULL;
    int **c = NULL;
    int ra = 0, ca = 0, rb = 0, cb = 0;
    int rc = read_full_matrix(&a, &ra, &ca);
    if (rc == SUCCESS) {
        rc = read_full_matrix(&b, &rb, &cb);
    }
    if (rc == SUCCESS && (ra != rb || ca != cb)) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        rc = first_type_alloc(&c, ra, ca);
    }
    if (rc == SUCCESS) {
        add(a, b, ra, ca, c);
        print_matrix(c, ra, ca);
    }
    free_rows(a, ra);
    free_rows(b, rb);
    free_rows(c, ra);
    return rc;
}

int op_mul(void) {
    int **a = NULL;
    int **b = NULL;
    int **c = NULL;
    int ra = 0, ca = 0, rb = 0, cb = 0;
    int rc = read_full_matrix(&a, &ra, &ca);
    if (rc == SUCCESS) {
        rc = read_full_matrix(&b, &rb, &cb);
    }
    if (rc == SUCCESS && ca != rb) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        rc = first_type_alloc(&c, ra, cb);
    }
    if (rc == SUCCESS) {
        multiply(a, ra, ca, b, cb, c);
        print_matrix(c, ra, cb);
    }
    free_rows(a, ra);
    free_rows(b, rb);
    free_rows(c, ra);
    return rc;
}

int op_transpose(void) {
    int **a = NULL;
    int **c = NULL;
    int ra = 0, ca = 0;
    int rc = read_full_matrix(&a, &ra, &ca);
    if (rc == SUCCESS) {
        rc = first_type_alloc(&c, ca, ra);
    }
    if (rc == SUCCESS) {
        transpose_into(a, ra, ca, c);
        print_matrix(c, ca, ra);
    }
    free_rows(a, ra);
    free_rows(c, ca);
    return rc;
}

void add(int **a, int **b, int rows, int cols, int **c) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            c[i][j] = a[i][j] + b[i][j];
        }
    }
}

void multiply(int **a, int ra, int ca, int **b, int cb, int **c) {
    for (int i = 0; i < ra; ++i) {
        for (int j = 0; j < cb; ++j) {
            int s = 0;
            for (int k = 0; k < ca; ++k) {
                s += a[i][k] * b[k][j];
            }
            c[i][j] = s;
        }
    }
}

void transpose_into(int **a, int rows, int cols, int **c) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            c[j][i] = a[i][j];
        }
    }
}

int end_of_file(int mode) {
    int c = getchar();
    return mode == 0 ? !(c == '\n') : !(c == '\n' || feof(stdin));
}

int read_array(int *a, int n, int m) {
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

int read_rows(int **matrix, int rows, int cols) {
    int rc = SUCCESS;
    for (int i = 0; i < rows && rc == SUCCESS; ++i) {
        int mode = (i == rows - 1) ? 1 : 0;
        rc = read_array(matrix[i], cols, mode);
    }
    return rc;
}

int read_full_matrix(int ***matrix, int *rows, int *cols) {
    int dims[2] = {0, 0};
    int rc = read_array(dims, 2, 0);
    if (rc == SUCCESS && (dims[0] <= 0 || dims[1] <= 0)) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        rc = first_type_alloc(matrix, dims[0], dims[1]);
    }
    if (rc == SUCCESS) {
        *rows = dims[0];
        *cols = dims[1];
        rc = read_rows(*matrix, dims[0], dims[1]);
    }
    return rc;
}

int first_type_alloc(int ***matrix, int row, int col) {
    int rc = SUCCESS;
    int **p = malloc(sizeof(int *) * row);
    if (p == NULL) {
        rc = ERROR;
    }
    for (int i = 0; i < row && rc == SUCCESS; ++i) {
        p[i] = malloc(sizeof(int) * col);
        if (p[i] == NULL) {
            rc = ERROR;
            free_rows(p, i);
        }
    }
    if (rc == SUCCESS) {
        *matrix = p;
    }
    return rc;
}

void free_rows(int **matrix, int rows) {
    if (matrix != NULL) {
        for (int i = 0; i < rows; ++i) {
            free(matrix[i]);
        }
        free(matrix);
    }
}

void print_matrix(int **matrix, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (j > 0) {
                printf(" ");
            }
            printf("%d", matrix[i][j]);
        }
        if (i < rows - 1) {
            printf("\n");
        }
    }
}
