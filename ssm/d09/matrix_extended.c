#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 100

int input_int(int *value);
int input_matrix_size(int *rows, int *cols);
int is_valid_end_of_input(void);

int allocate_matrix_dynamic(
    int ***matrix,
    int rows,
    int cols,
    int choice
);

int allocate_matrix_jagged(int ***matrix, int rows, int cols);
int allocate_matrix_flat(int ***matrix, int rows, int cols);
int allocate_matrix_pool(int ***matrix, int rows, int cols);

int input_matrix_static(
    int matrix[MAX_SIZE][MAX_SIZE],
    int rows,
    int cols
);

int input_matrix_dynamic(
    int **matrix,
    int rows,
    int cols
);

void output_matrix_static(
    const int matrix[MAX_SIZE][MAX_SIZE],
    int rows,
    int cols
);

void output_matrix_dynamic(
    const int *const *matrix,
    int rows,
    int cols
);

void output_row_maxima_static(
    const int matrix[MAX_SIZE][MAX_SIZE],
    int rows,
    int cols
);

void output_row_maxima_dynamic(
    const int *const *matrix,
    int rows,
    int cols
);

void output_column_minima_static(
    const int matrix[MAX_SIZE][MAX_SIZE],
    int rows,
    int cols
);

void output_column_minima_dynamic(
    const int *const *matrix,
    int rows,
    int cols
);

void output_extended_matrix_static(
    const int matrix[MAX_SIZE][MAX_SIZE],
    int rows,
    int cols
);

void output_extended_matrix_dynamic(
    const int *const *matrix,
    int rows,
    int cols
);

void free_matrix_dynamic(int ***matrix, int rows, int choice);

int process_static(int rows, int cols);
int process_dynamic(int rows, int cols, int choice);

int main(void) {
    int is_success = TRUE;
    int result_status = 0;
    int choice = 0;
    int rows = 0;
    int cols = 0;

    is_success = input_int(&choice);

    if (!is_success || choice < 1 || choice > 4) {
        is_success = FALSE;
    }

    if (is_success) {
        is_success = input_matrix_size(&rows, &cols);

        if (!is_success || rows <= 0 || cols <= 0) {
            is_success = FALSE;
        }
    }

    if (is_success) {
        if (choice == 1) {
            is_success = process_static(rows, cols);
        } else {
            is_success = process_dynamic(rows, cols, choice);
        }
    }

    if (!is_success) {
        printf("n/a");
        result_status = 1;
    }

    return result_status;
}

int process_static(int rows, int cols) {
    int is_success = TRUE;

    if (rows > MAX_SIZE || cols > MAX_SIZE) {
        is_success = FALSE;
    } else {
        int matrix[MAX_SIZE][MAX_SIZE];

        is_success = input_matrix_static(matrix, rows, cols);

        if (is_success) {
            output_extended_matrix_static(matrix, rows, cols);
        }
    }

    return is_success;
}

int process_dynamic(int rows, int cols, int choice) {
    int is_success = TRUE;
    int **matrix = NULL;

    is_success = allocate_matrix_dynamic(
        &matrix,
        rows,
        cols,
        choice
    );

    if (is_success) {
        is_success = input_matrix_dynamic(matrix, rows, cols);

        if (is_success) {
            output_extended_matrix_dynamic(
                (const int *const *)matrix,
                rows,
                cols
            );
        }
    }

    free_matrix_dynamic(&matrix, rows, choice);

    return is_success;
}

int input_int(int *value) {
    int is_success = TRUE;

    if (scanf("%d", value) != 1) {
        is_success = FALSE;
    }

    if (is_success) {
        is_success = is_valid_end_of_input();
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
        is_success = is_valid_end_of_input();
    }

    return is_success;
}

int is_valid_end_of_input(void) {
    int is_successful_input = TRUE;
    char next_char = '\0';
    int status = scanf("%c", &next_char);

    if (status == 1) {
        if (next_char != '\n') {
            is_successful_input = FALSE;
        }
    } else if (status != EOF) {
        is_successful_input = FALSE;
    }

    return is_successful_input;
}

int allocate_matrix_dynamic(
    int ***matrix,
    int rows,
    int cols,
    int choice
) {
    int is_success = TRUE;

    if (choice == 2) {
        is_success = allocate_matrix_jagged(matrix, rows, cols);
    } else if (choice == 3) {
        is_success = allocate_matrix_flat(matrix, rows, cols);
    } else if (choice == 4) {
        is_success = allocate_matrix_pool(matrix, rows, cols);
    } else {
        is_success = FALSE;
    }

    return is_success;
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
        free_matrix_dynamic(matrix, rows, 2);
    }

    return is_success;
}

int allocate_matrix_flat(int ***matrix, int rows, int cols) {
    int is_success = TRUE;
    int i = 0;
    int *data = NULL;
    void *buffer = NULL;

    size_t pointers_size =
        (size_t)rows * sizeof(int *);

    size_t data_size =
        (size_t)rows * (size_t)cols * sizeof(int);

    buffer = malloc(pointers_size + data_size);

    if (buffer == NULL) {
        *matrix = NULL;
        is_success = FALSE;
    } else {
        *matrix = buffer;

        data = (int *)(
            (char *)buffer + pointers_size
        );

        while (i < rows) {
            (*matrix)[i] = data + i * cols;
            i++;
        }
    }

    return is_success;
}

int allocate_matrix_pool(int ***matrix, int rows, int cols) {
    int is_success = TRUE;
    int i = 0;
    int *data = NULL;

    *matrix = malloc((size_t)rows * sizeof(int *));

    data = malloc(
        (size_t)rows *
        (size_t)cols *
        sizeof(int)
    );

    if (*matrix == NULL || data == NULL) {
        free(*matrix);
        free(data);

        *matrix = NULL;
        is_success = FALSE;
    } else {
        while (i < rows) {
            (*matrix)[i] = data + i * cols;
            i++;
        }
    }

    return is_success;
}

int input_matrix_static(
    int matrix[MAX_SIZE][MAX_SIZE],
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

        i++;
    }

    if (is_success) {
        is_success = is_valid_end_of_input();
    }

    return is_success;
}

int input_matrix_dynamic(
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

        i++;
    }

    if (is_success) {
        is_success = is_valid_end_of_input();
    }

    return is_success;
}

void output_matrix_static(
    const int matrix[MAX_SIZE][MAX_SIZE],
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

void output_matrix_dynamic(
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

void output_row_maxima_static(
    const int matrix[MAX_SIZE][MAX_SIZE],
    int rows,
    int cols
) {
    int i = 0;

    while (i < rows) {
        int j = 1;
        int maximum = matrix[i][0];

        while (j < cols) {
            if (matrix[i][j] > maximum) {
                maximum = matrix[i][j];
            }

            j++;
        }

        if (i > 0) {
            printf(" ");
        }

        printf("%d", maximum);
        i++;
    }
}

void output_row_maxima_dynamic(
    const int *const *matrix,
    int rows,
    int cols
) {
    int i = 0;

    while (i < rows) {
        int j = 1;
        int maximum = matrix[i][0];

        while (j < cols) {
            if (matrix[i][j] > maximum) {
                maximum = matrix[i][j];
            }

            j++;
        }

        if (i > 0) {
            printf(" ");
        }

        printf("%d", maximum);
        i++;
    }
}

void output_column_minima_static(
    const int matrix[MAX_SIZE][MAX_SIZE],
    int rows,
    int cols
) {
    int j = 0;

    while (j < cols) {
        int i = 1;
        int minimum = matrix[0][j];

        while (i < rows) {
            if (matrix[i][j] < minimum) {
                minimum = matrix[i][j];
            }

            i++;
        }

        if (j > 0) {
            printf(" ");
        }

        printf("%d", minimum);
        j++;
    }
}

void output_column_minima_dynamic(
    const int *const *matrix,
    int rows,
    int cols
) {
    int j = 0;

    while (j < cols) {
        int i = 1;
        int minimum = matrix[0][j];

        while (i < rows) {
            if (matrix[i][j] < minimum) {
                minimum = matrix[i][j];
            }

            i++;
        }

        if (j > 0) {
            printf(" ");
        }

        printf("%d", minimum);
        j++;
    }
}

void output_extended_matrix_static(
    const int matrix[MAX_SIZE][MAX_SIZE],
    int rows,
    int cols
) {
    output_matrix_static(matrix, rows, cols);
    printf("\n");
    output_row_maxima_static(matrix, rows, cols);
    printf("\n");
    output_column_minima_static(matrix, rows, cols);
}

void output_extended_matrix_dynamic(
    const int *const *matrix,
    int rows,
    int cols
) {
    output_matrix_dynamic(matrix, rows, cols);
    printf("\n");
    output_row_maxima_dynamic(matrix, rows, cols);
    printf("\n");
    output_column_minima_dynamic(matrix, rows, cols);
}

void free_matrix_dynamic(int ***matrix, int rows, int choice) {
    if (matrix != NULL && *matrix != NULL) {
        if (choice == 2) {
            int i = 0;

            while (i < rows) {
                free((*matrix)[i]);
                (*matrix)[i] = NULL;
                i++;
            }

            free(*matrix);
        } else if (choice == 3) {
            free(*matrix);
        } else if (choice == 4) {
            if (rows > 0) {
                free((*matrix)[0]);
                (*matrix)[0] = NULL;
            }

            free(*matrix);
        }

        *matrix = NULL;
    }
}
