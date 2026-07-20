#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

int input_matrix_size(int *rows, int *cols);
int input_matrix(double **matrix, int rows, int cols);
int is_valid_end_of_input(int allow_eof);

int allocate_matrix(double ***matrix, int rows, int cols);
void free_matrix(double ***matrix, int rows);

void create_minor(
    const double *const *matrix,
    int size,
    int excluded_row,
    int excluded_col,
    double **minor
);

int calculate_determinant(
    const double *const *matrix,
    int size,
    double *determinant
);

void output_determinant(double determinant);

int main(void) {
    int is_success = TRUE;
    int result_status = 0;
    int rows = 0;
    int cols = 0;
    double **matrix = NULL;
    double determinant = 0.0;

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
        is_success = calculate_determinant(
            (const double *const *)matrix,
            rows,
            &determinant
        );
    }

    if (is_success) {
        output_determinant(determinant);
    } else {
        printf("n/a");
        result_status = 1;
    }

    free_matrix(&matrix, rows);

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
        is_success = is_valid_end_of_input(FALSE);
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
            int allow_eof = i == rows - 1;

            is_success = is_valid_end_of_input(allow_eof);
        }

        i++;
    }

    return is_success;
}

int is_valid_end_of_input(int allow_eof) {
    int is_success = TRUE;
    int next_char = getchar();

    if (next_char != '\n' && !(allow_eof && feof(stdin))) {
        is_success = FALSE;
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

void create_minor(
    const double *const *matrix,
    int size,
    int excluded_row,
    int excluded_col,
    double **minor
) {
    int minor_row = 0;

    while (minor_row < size - 1) {
        int source_row =
            minor_row < excluded_row ? minor_row : minor_row + 1;
        int minor_col = 0;

        while (minor_col < size - 1) {
            int source_col =
                minor_col < excluded_col ? minor_col : minor_col + 1;

            minor[minor_row][minor_col] = matrix[source_row][source_col];
            minor_col++;
        }

        minor_row++;
    }
}

int calculate_determinant(
    const double *const *matrix,
    int size,
    double *determinant
) {
    int is_success = TRUE;

    *determinant = 0.0;

    if (size == 1) {
        *determinant = matrix[0][0];
    } else if (size == 2) {
        *determinant =
            matrix[0][0] * matrix[1][1] -
            matrix[0][1] * matrix[1][0];
    } else {
        double **minor = NULL;

        is_success = allocate_matrix(&minor, size - 1, size - 1);

        if (is_success) {
            int col = 0;
            int sign = 1;

            while (is_success && col < size) {
                double minor_determinant = 0.0;

                create_minor(matrix, size, 0, col, minor);

                is_success = calculate_determinant(
                    (const double *const *)minor,
                    size - 1,
                    &minor_determinant
                );

                if (is_success) {
                    *determinant +=
                        sign *
                        matrix[0][col] *
                        minor_determinant;
                }

                sign = -sign;
                col++;
            }

            free_matrix(&minor, size - 1);
        }
    }

    return is_success;
}

void output_determinant(double determinant) {
    if (determinant < 0.5e-6 && determinant > -0.5e-6) {
        determinant = 0.0;
    }

    printf("%.6f", determinant);
}
