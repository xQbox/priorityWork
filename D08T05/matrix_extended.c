#include <stdio.h>
#include <stdlib.h>
#define SUCCESS 0
#define ERROR 1
#define STATIC_MAX 100

int end_of_file(int mode);
int read_array(int *a, int n, int m);
int read_config(int *method, int *rows, int *cols);
int read_rows(int **matrix, int rows, int cols);
void print_matrix(int **matrix, int rows, int cols);
void print_row_maxima(int **matrix, int rows, int cols);
void print_col_minima(int **matrix, int rows, int cols);
void print_extended(int **matrix, int rows, int cols);

int first_type_alloc(int ***matrix, int row, int col);
int second_type_alloc(int ***matrix, int row, int col);
int third_type_alloc(int ***matrix, int row, int col);
int static_build(int ***matrix, int backing[][STATIC_MAX], int **static_rows, int rows, int cols);
int build_matrix(int method, int rows, int cols, int ***matrix, int backing[][STATIC_MAX], int **static_rows);
void free_partial(int **p, int count);
int free_matrix(int **matrix, int method, int rows);

int main() {
    int **matrix = NULL;
    int backing[STATIC_MAX][STATIC_MAX];
    int *static_rows[STATIC_MAX];
    int method = 0;
    int rows = 0;
    int cols = 0;
    int rc = read_config(&method, &rows, &cols);
    if (rc == SUCCESS) {
        rc = build_matrix(method, rows, cols, &matrix, backing, static_rows);
    }
    if (rc == SUCCESS) {
        rc = read_rows(matrix, rows, cols);
    }
    if (rc == SUCCESS) {
        print_extended(matrix, rows, cols);
    } else {
        printf("n/a");
    }
    free_matrix(matrix, method, rows);
    return rc;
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

int read_config(int *method, int *rows, int *cols) {
    int dims[2] = {0, 0};
    int rc = read_array(method, 1, 0);
    if (rc == SUCCESS) {
        rc = read_array(dims, 2, 0);
    }
    if (rc == SUCCESS && (dims[0] <= 0 || dims[1] <= 0)) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        *rows = dims[0];
        *cols = dims[1];
    }
    return rc;
}

int read_rows(int **matrix, int rows, int cols) {
    int rc = SUCCESS;
    for (int i = 0; i < rows && rc == SUCCESS; ++i) {
        int mode = (i == rows - 1) ? 1 : 0;
        rc = read_array(matrix[i], cols, mode);
    }
    return rc;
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

void print_row_maxima(int **matrix, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        int mx = matrix[i][0];
        for (int j = 1; j < cols; ++j) {
            if (matrix[i][j] > mx) {
                mx = matrix[i][j];
            }
        }
        if (i > 0) {
            printf(" ");
        }
        printf("%d", mx);
    }
}

void print_col_minima(int **matrix, int rows, int cols) {
    for (int j = 0; j < cols; ++j) {
        int mn = matrix[0][j];
        for (int i = 1; i < rows; ++i) {
            if (matrix[i][j] < mn) {
                mn = matrix[i][j];
            }
        }
        if (j > 0) {
            printf(" ");
        }
        printf("%d", mn);
    }
}

void print_extended(int **matrix, int rows, int cols) {
    print_matrix(matrix, rows, cols);
    printf("\n");
    print_row_maxima(matrix, rows, cols);
    printf("\n");
    print_col_minima(matrix, rows, cols);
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
            free_partial(p, i);
        }
    }
    if (rc == SUCCESS) {
        *matrix = p;
    }
    return rc;
}

int second_type_alloc(int ***matrix, int row, int col) {
    int rc = SUCCESS;
    int **p = malloc(sizeof(int *) * row + sizeof(int) * row * col);
    if (p == NULL) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        int *base = (int *)(p + row);
        for (int i = 0; i < row; ++i) {
            p[i] = base + i * col;
        }
        *matrix = p;
    }
    return rc;
}

int third_type_alloc(int ***matrix, int row, int col) {
    int rc = SUCCESS;
    int *data = NULL;
    int **p = malloc(sizeof(int *) * row);
    if (p == NULL) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        data = malloc(sizeof(int) * row * col);
        if (data == NULL) {
            rc = ERROR;
            free(p);
        }
    }
    if (rc == SUCCESS) {
        for (int i = 0; i < row; ++i) {
            p[i] = data + i * col;
        }
        *matrix = p;
    }
    return rc;
}

int static_build(int ***matrix, int backing[][STATIC_MAX], int **static_rows, int rows, int cols) {
    int rc = SUCCESS;
    if (rows > STATIC_MAX || cols > STATIC_MAX) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        for (int i = 0; i < rows; ++i) {
            static_rows[i] = backing[i];
        }
        *matrix = static_rows;
    }
    return rc;
}

int build_matrix(int method, int rows, int cols, int ***matrix, int backing[][STATIC_MAX],
                 int **static_rows) {
    int rc = SUCCESS;
    if (method == 1) {
        rc = first_type_alloc(matrix, rows, cols);
    } else if (method == 2) {
        rc = second_type_alloc(matrix, rows, cols);
    } else if (method == 3) {
        rc = third_type_alloc(matrix, rows, cols);
    } else if (method == 4) {
        rc = static_build(matrix, backing, static_rows, rows, cols);
    } else {
        rc = ERROR;
    }
    return rc;
}

void free_partial(int **p, int count) {
    for (int i = 0; i < count; ++i) {
        free(p[i]);
    }
    free(p);
}

int free_matrix(int **matrix, int method, int rows) {
    int rc = SUCCESS;
    if (matrix == NULL) {
        rc = ERROR;
    }
    if (rc == SUCCESS && method == 1) {
        free_partial(matrix, rows);
    }
    if (rc == SUCCESS && method == 2) {
        free(matrix);
    }
    if (rc == SUCCESS && method == 3) {
        free(matrix[0]);
        free(matrix);
    }
    return rc;
}
