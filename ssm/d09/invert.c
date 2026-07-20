#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0
#define EPSILON 1e-9

int input_matrix_size(int *rows, int *cols);
int input_matrix(double **matrix, int rows, int cols);
int is_valid_end_of_line(int allow_end_of_file);

int allocate_matrix(double ***matrix, int rows, int cols);
void free_matrix(double ***matrix, int rows);

void fill_matrix_minor(
    double **matrix,
    int size,
    int excluded_row,
    int excluded_col,
    double **minor
);

double calculate_determinant(double **matrix, int size);
double normalize_zero(double value);

void fill_inverse_matrix(
    double **matrix,
    int size,
    double determinant,
    double **inverse_matrix,
    double **minor
);

int calculate_inverse_matrix(
    double **matrix,
    int size,
    double determinant,
    double **inverse_matrix
);

void output_matrix(
    const double *const *matrix,
    int rows,
    int cols
);

int main(void) {
    int is_success = TRUE;
    int result_status = 0;
    int rows = 0;
    int cols = 0;
    double determinant = 0.0;
    double **matrix = NULL;
    double **inverse_matrix = NULL;

    is_success = input_matrix_size(&rows, &cols);

    if (!is_success || rows <= 0 || cols <= 0 || rows != cols) {
        is_success = FALSE;
    }

    if (is_success) {
        is_success = allocate_matrix(&matrix, rows, cols);
    }

    if (is_success) {
        is_success = input_matrix(matrix, rows, cols);
    }

    if (is_success) {
        determinant = calculate_determinant(matrix, rows);

        if (determinant > -EPSILON && determinant < EPSILON) {
            is_success = FALSE;
        }
    }

    if (is_success) {
        is_success = allocate_matrix(&inverse_matrix, rows, cols);
    }

    if (is_success) {
        is_success = calculate_inverse_matrix(
            matrix,
            rows,
            determinant,
            inverse_matrix
        );
    }

    if (is_success) {
        output_matrix(
            (const double *const *)inverse_matrix,
            rows,
            cols
        );
    } else {
        printf("n/a");
        result_status = 1;
    }

    free_matrix(&matrix, rows);
    free_matrix(&inverse_matrix, rows);

    return result_status;
}

int input_matrix_size(int *rows, int *cols) {
    int is_success = TRUE;

    if (scanf("%d", rows) != 1) {
        is_success = FALSE;
    }

    if (is_success && scanf("%d", cols) != 1) {
        is_success = FALSE;
    }

    if (is_success) {
        is_success = is_valid_end_of_line(FALSE);
    }

    return is_success;
}

int input_matrix(double **matrix, int rows, int cols) {
    int is_success = TRUE;
    int i = 0;

    while (is_success && i < rows) {
        int j = 0;

        while (is_success && j < cols) {
            if (scanf("%lf", &matrix[i][j]) != 1) {
                is_success = FALSE;
            }

            j++;
        }

        if (is_success) {
            int allow_end_of_file = i == rows - 1;

            is_success = is_valid_end_of_line(allow_end_of_file);
        }

        i++;
    }

    return is_success;
}

int is_valid_end_of_line(int allow_end_of_file) {
    int is_success = TRUE;
    int next_char = getchar();

    if (next_char != '\n') {
        if (!allow_end_of_file || !feof(stdin)) {
            is_success = FALSE;
        }
    }

    return is_success;
}

int allocate_matrix(double ***matrix, int rows, int cols) {
    int is_success = TRUE;
    int i = 0;

    *matrix = malloc((size_t)rows * sizeof(double *));

    if (*matrix == NULL) {
        is_success = FALSE;
    }

    if (is_success) {
        while (i < rows) {
            (*matrix)[i] = NULL;
            i++;
        }

        i = 0;
    }

    while (is_success && i < rows) {
        (*matrix)[i] = malloc((size_t)cols * sizeof(double));

        if ((*matrix)[i] == NULL) {
            is_success = FALSE;
        }

        i++;
    }

    if (!is_success) {
        free_matrix(matrix, rows);
    }

    return is_success;
}

void free_matrix(double ***matrix, int rows) {
    if (matrix != NULL && *matrix != NULL) {
        int i = 0;

        while (i < rows) {
            free((*matrix)[i]);
            (*matrix)[i] = NULL;
            i++;
        }

        free(*matrix);
        *matrix = NULL;
    }
}

void fill_matrix_minor(
    double **matrix,
    int size,
    int excluded_row,
    int excluded_col,
    double **minor
) {
    int i = 0;

    while (i < size - 1) {
        int source_row = i < excluded_row ? i : i + 1;
        int j = 0;

        while (j < size - 1) {
            int source_col = j < excluded_col ? j : j + 1;

            minor[i][j] = matrix[source_row][source_col];
            j++;
        }

        i++;
    }
}

double calculate_determinant(double **matrix, int size) {
    double determinant = 0.0;

    if (size == 1) {
        determinant = matrix[0][0];
    } else if (size == 2) {
        determinant =
            matrix[0][0] * matrix[1][1] -
            matrix[0][1] * matrix[1][0];
    } else {
        double **minor = NULL;
        int is_success = allocate_matrix(&minor, size - 1, size - 1);

        if (is_success) {
            int sign = 1;
            int j = 0;

            while (j < size) {
                fill_matrix_minor(matrix, size, 0, j, minor);

                determinant +=
                    sign *
                    matrix[0][j] *
                    calculate_determinant(minor, size - 1);

                sign = -sign;
                j++;
            }

            free_matrix(&minor, size - 1);
        }
    }

    return determinant;
}

double normalize_zero(double value) {
    double result = value;

    if (result > -0.5e-6 && result < 0.5e-6) {
        result = 0.0;
    }

    return result;
}

void fill_inverse_matrix(
    double **matrix,
    int size,
    double determinant,
    double **inverse_matrix,
    double **minor
) {
    int i = 0;

    while (i < size) {
        int j = 0;

        while (j < size) {
            double sign = (i + j) % 2 == 0 ? 1.0 : -1.0;

            fill_matrix_minor(matrix, size, j, i, minor);

            inverse_matrix[i][j] =
                sign * calculate_determinant(minor, size - 1) /
                determinant;

            j++;
        }

        i++;
    }
}

int calculate_inverse_matrix(
    double **matrix,
    int size,
    double determinant,
    double **inverse_matrix
) {
    int is_success = TRUE;

    if (size == 1) {
        inverse_matrix[0][0] = 1.0 / determinant;
    } else {
        double **minor = NULL;

        is_success = allocate_matrix(&minor, size - 1, size - 1);

        if (is_success) {
            fill_inverse_matrix(
                matrix,
                size,
                determinant,
                inverse_matrix,
                minor
            );

            free_matrix(&minor, size - 1);
        }
    }

    return is_success;
}

void output_matrix(
    const double *const *matrix,
    int rows,
    int cols
) {
    int i = 0;

    while (i < rows) {
        int j = 0;

        while (j < cols) {
            if (j > 0) {
                printf(" ");
            }

            printf("%.6f", normalize_zero(matrix[i][j]));
            j++;
        }

        if (i < rows - 1) {
            printf("\n");
        }

        i++;
    }
}
