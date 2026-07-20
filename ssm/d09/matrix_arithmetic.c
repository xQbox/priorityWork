#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

int input_int(int *value);
int input_matrix_size(int *rows, int *cols);
int input_matrix(int ***matrix, int *rows, int *cols);

int input_matrix_values(
    int **matrix,
    int rows,
    int cols
);

int is_valid_end_of_input(int allow_end_of_file);

int allocate_matrix_jagged(int ***matrix, int rows, int cols);
void free_matrix_jagged(int ***matrix, int rows);

void output_matrix(
    const int *const *matrix,
    int rows,
    int cols
);

void add_matrices(
    const int *const *first_matrix,
    const int *const *second_matrix,
    int rows,
    int cols,
    int **result_matrix
);

void multiply_matrices(
    const int *const *first_matrix,
    int first_rows,
    int first_cols,
    const int *const *second_matrix,
    int second_cols,
    int **result_matrix
);

void transpose_matrix(
    const int *const *matrix,
    int rows,
    int cols,
    int **result_matrix
);

int process_matrix_sum(void);
int process_matrix_multiplication(void);
int process_matrix_transposition(void);

int main(void) {
    int is_success = TRUE;
    int result_status = 0;
    int choice = 0;

    is_success = input_int(&choice);

    if (!is_success || choice < 1 || choice > 3) {
        is_success = FALSE;
    }

    if (is_success) {
        if (choice == 1) {
            is_success = process_matrix_sum();
        } else if (choice == 2) {
            is_success = process_matrix_multiplication();
        } else if (choice == 3) {
            is_success = process_matrix_transposition();
        }
    }

    if (!is_success) {
        printf("n/a");
        result_status = 1;
    }

    return result_status;
}

int process_matrix_sum(void) {
    int is_success = TRUE;
    int **first_matrix = NULL;
    int **second_matrix = NULL;
    int **result_matrix = NULL;
    int first_rows = 0;
    int first_cols = 0;
    int second_rows = 0;
    int second_cols = 0;

    is_success = input_matrix(
        &first_matrix,
        &first_rows,
        &first_cols
    );

    if (is_success) {
        is_success = input_matrix(
            &second_matrix,
            &second_rows,
            &second_cols
        );
    }

    if (
        is_success &&
        (first_rows != second_rows || first_cols != second_cols)
    ) {
        is_success = FALSE;
    }

    if (is_success) {
        is_success = allocate_matrix_jagged(
            &result_matrix,
            first_rows,
            first_cols
        );
    }

    if (is_success) {
        add_matrices(
            (const int *const *)first_matrix,
            (const int *const *)second_matrix,
            first_rows,
            first_cols,
            result_matrix
        );

        output_matrix(
            (const int *const *)result_matrix,
            first_rows,
            first_cols
        );
    }

    free_matrix_jagged(&first_matrix, first_rows);
    free_matrix_jagged(&second_matrix, second_rows);
    free_matrix_jagged(&result_matrix, first_rows);

    return is_success;
}

int process_matrix_multiplication(void) {
    int is_success = TRUE;
    int **first_matrix = NULL;
    int **second_matrix = NULL;
    int **result_matrix = NULL;
    int first_rows = 0;
    int first_cols = 0;
    int second_rows = 0;
    int second_cols = 0;

    is_success = input_matrix(
        &first_matrix,
        &first_rows,
        &first_cols
    );

    if (is_success) {
        is_success = input_matrix(
            &second_matrix,
            &second_rows,
            &second_cols
        );
    }

    if (is_success && first_cols != second_rows) {
        is_success = FALSE;
    }

    if (is_success) {
        is_success = allocate_matrix_jagged(
            &result_matrix,
            first_rows,
            second_cols
        );
    }

    if (is_success) {
        multiply_matrices(
            (const int *const *)first_matrix,
            first_rows,
            first_cols,
            (const int *const *)second_matrix,
            second_cols,
            result_matrix
        );

        output_matrix(
            (const int *const *)result_matrix,
            first_rows,
            second_cols
        );
    }

    free_matrix_jagged(&first_matrix, first_rows);
    free_matrix_jagged(&second_matrix, second_rows);
    free_matrix_jagged(&result_matrix, first_rows);

    return is_success;
}

int process_matrix_transposition(void) {
    int is_success = TRUE;
    int **matrix = NULL;
    int **result_matrix = NULL;
    int rows = 0;
    int cols = 0;

    is_success = input_matrix(&matrix, &rows, &cols);

    if (is_success) {
        is_success = allocate_matrix_jagged(
            &result_matrix,
            cols,
            rows
        );
    }

    if (is_success) {
        transpose_matrix(
            (const int *const *)matrix,
            rows,
            cols,
            result_matrix
        );

        output_matrix(
            (const int *const *)result_matrix,
            cols,
            rows
        );
    }

    free_matrix_jagged(&matrix, rows);
    free_matrix_jagged(&result_matrix, cols);

    return is_success;
}

int input_int(int *value) {
    int is_success = TRUE;

    if (scanf("%d", value) != 1) {
        is_success = FALSE;
    }

    if (is_success) {
        is_success = is_valid_end_of_input(FALSE);
    }

    return is_success;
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

int input_matrix(int ***matrix, int *rows, int *cols) {
    int is_success = TRUE;
    int input_rows = 0;
    int input_cols = 0;

    is_success = input_matrix_size(&input_rows, &input_cols);

    if (!is_success || input_rows <= 0 || input_cols <= 0) {
        is_success = FALSE;
    }

    if (is_success) {
        is_success = allocate_matrix_jagged(
            matrix,
            input_rows,
            input_cols
        );
    }

    if (is_success) {
        *rows = input_rows;
        *cols = input_cols;

        is_success = input_matrix_values(
            *matrix,
            input_rows,
            input_cols
        );
    }

    return is_success;
}

int input_matrix_values(
    int **matrix,
    int rows,
    int cols
) {
    int is_success = TRUE;
    int i = 0;

    while (is_success && i < rows) {
        int j = 0;

        while (is_success && j < cols) {
            if (scanf("%d", &matrix[i][j]) != 1) {
                is_success = FALSE;
            }

            j++;
        }

        if (is_success) {
            int allow_end_of_file = i == rows - 1;

            is_success = is_valid_end_of_input(
                allow_end_of_file
            );
        }

        i++;
    }

    return is_success;
}

int is_valid_end_of_input(int allow_end_of_file) {
    int is_successful_input = TRUE;
    char next_char = '\0';
    int status = scanf("%c", &next_char);

    if (status == 1) {
        if (next_char != '\n') {
            is_successful_input = FALSE;
        }
    } else if (status != EOF || !allow_end_of_file) {
        is_successful_input = FALSE;
    }

    return is_successful_input;
}

int allocate_matrix_jagged(int ***matrix, int rows, int cols) {
    int is_success = TRUE;
    int i = 0;

    *matrix = malloc((size_t)rows * sizeof(int *));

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
        (*matrix)[i] = malloc((size_t)cols * sizeof(int));

        if ((*matrix)[i] == NULL) {
            is_success = FALSE;
        }

        i++;
    }

    if (!is_success) {
        free_matrix_jagged(matrix, rows);
    }

    return is_success;
}

void free_matrix_jagged(int ***matrix, int rows) {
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

void output_matrix(
    const int *const *matrix,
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

            printf("%d", matrix[i][j]);
            j++;
        }

        if (i < rows - 1) {
            printf("\n");
        }

        i++;
    }
}

void add_matrices(
    const int *const *first_matrix,
    const int *const *second_matrix,
    int rows,
    int cols,
    int **result_matrix
) {
    int i = 0;

    while (i < rows) {
        int j = 0;

        while (j < cols) {
            result_matrix[i][j] =
                first_matrix[i][j] + second_matrix[i][j];

            j++;
        }

        i++;
    }
}

void multiply_matrices(
    const int *const *first_matrix,
    int first_rows,
    int first_cols,
    const int *const *second_matrix,
    int second_cols,
    int **result_matrix
) {
    int i = 0;

    while (i < first_rows) {
        int j = 0;

        while (j < second_cols) {
            int k = 0;
            int sum = 0;

            while (k < first_cols) {
                sum += first_matrix[i][k] * second_matrix[k][j];
                k++;
            }

            result_matrix[i][j] = sum;
            j++;
        }

        i++;
    }
}

void transpose_matrix(
    const int *const *matrix,
    int rows,
    int cols,
    int **result_matrix
) {
    int i = 0;

    while (i < rows) {
        int j = 0;

        while (j < cols) {
            result_matrix[j][i] = matrix[i][j];
            j++;
        }

        i++;
    }
}
