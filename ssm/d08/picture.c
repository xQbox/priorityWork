#include <stdio.h>

#define PICTURE_ROWS 15
#define PICTURE_COLS 13
#define SUN_ROWS 6
#define SUN_COLS 5

void initialize_matrix_rows(
    int *data,
    int **matrix,
    int rows,
    int cols
);

void clear_matrix(int **matrix, int rows, int cols);

void set_row_segment(
    int **matrix,
    int row,
    int start_col,
    const int *values,
    int length
);

void set_column(
    int **matrix,
    int col,
    const int *values,
    int length
);

void draw_frame(
    int **picture,
    const int *horizontal_frame,
    const int *vertical_frame
);

void draw_sun(
    int **picture,
    const int sun[SUN_ROWS][SUN_COLS]
);

void draw_tree(
    int **picture,
    const int *foliage,
    const int *trunk
);

void create_picture(int **picture, int rows, int cols);

void output_matrix_dynamic(
    const int *const *matrix,
    int rows,
    int cols
);

int main(void) {
    int picture_data[PICTURE_ROWS][PICTURE_COLS];
    int *picture[PICTURE_ROWS];

    initialize_matrix_rows(
        picture_data[0],
        picture,
        PICTURE_ROWS,
        PICTURE_COLS
    );

    create_picture(picture, PICTURE_ROWS, PICTURE_COLS);

    output_matrix_dynamic(
        (const int *const *)picture,
        PICTURE_ROWS,
        PICTURE_COLS
    );

    return 0;
}

void initialize_matrix_rows(
    int *data,
    int **matrix,
    int rows,
    int cols
) {
    int i = 0;

    while (i < rows) {
        matrix[i] = data + i * cols;
        i++;
    }
}

void clear_matrix(int **matrix, int rows, int cols) {
    int i = 0;

    while (i < rows) {
        int j = 0;

        while (j < cols) {
            matrix[i][j] = 0;
            j++;
        }

        i++;
    }
}

void set_row_segment(
    int **matrix,
    int row,
    int start_col,
    const int *values,
    int length
) {
    int i = 0;

    while (i < length) {
        matrix[row][start_col + i] = values[i];
        i++;
    }
}

void set_column(
    int **matrix,
    int col,
    const int *values,
    int length
) {
    int i = 0;

    while (i < length) {
        matrix[i][col] = values[i];
        i++;
    }
}

void draw_frame(
    int **picture,
    const int *horizontal_frame,
    const int *vertical_frame
) {
    set_row_segment(picture, 0, 0, horizontal_frame, PICTURE_COLS);
    set_row_segment(picture, 7, 0, horizontal_frame, PICTURE_COLS);
    set_row_segment(picture, 14, 0, horizontal_frame, PICTURE_COLS);

    set_column(picture, 0, vertical_frame, PICTURE_ROWS);
    set_column(picture, 6, vertical_frame, PICTURE_ROWS);
    set_column(picture, 12, vertical_frame, PICTURE_ROWS);
}

void draw_sun(
    int **picture,
    const int sun[SUN_ROWS][SUN_COLS]
) {
    int i = 0;

    while (i < SUN_ROWS) {
        int j = 0;

        while (j < SUN_COLS) {
            picture[1 + i][7 + j] = sun[i][j];
            j++;
        }

        i++;
    }
}

void draw_tree(
    int **picture,
    const int *foliage,
    const int *trunk
) {
    set_row_segment(picture, 2, 3, foliage, 2);
    set_row_segment(picture, 3, 2, foliage, 4);
    set_row_segment(picture, 4, 2, foliage, 4);
    set_row_segment(picture, 5, 3, foliage, 2);

    set_row_segment(picture, 6, 3, trunk, 2);
    set_row_segment(picture, 8, 3, trunk, 2);
    set_row_segment(picture, 9, 3, trunk, 2);
    set_row_segment(picture, 10, 2, trunk, 4);
}

void create_picture(int **picture, int rows, int cols) {
    const int horizontal_frame[] = {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
    };

    const int vertical_frame[] = {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
    };

    const int tree_trunk[] = {7, 7, 7, 7};
    const int tree_foliage[] = {3, 3, 3, 3};

    const int sun[SUN_ROWS][SUN_COLS] = {
        {0, 6, 6, 6, 6},
        {0, 0, 6, 6, 6},
        {0, 0, 6, 6, 6},
        {0, 6, 0, 0, 6},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };

    clear_matrix(picture, rows, cols);
    draw_frame(picture, horizontal_frame, vertical_frame);
    draw_sun(picture, sun);
    draw_tree(picture, tree_foliage, tree_trunk);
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
