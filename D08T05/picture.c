#include <stdio.h>
#define N 15
#define M 13

void transform(int *buf, int **matr, int n, int m);
void reset_picture(int **picture, int n, int m);
void put_run(int **picture, int row, int col, const int *src, int len);
void put_col(int **picture, int col, const int *src, int len);
void draw_frame(int **picture, const int *frame_w, const int *frame_h);
void draw_sun(int **picture, int sun[][5]);
void draw_tree(int **picture, const int *foliage, const int *trunk);
void make_picture(int **picture, int n, int m);
void print_matrix(int **matrix, int rows, int cols);

int main(void) {
    int picture_data[N][M];
    int *picture[N];
    transform(picture_data[0], picture, N, M);
    make_picture(picture, N, M);
    print_matrix(picture, N, M);
    return 0;
}

void transform(int *buf, int **matr, int n, int m) {
    for (int i = 0; i < n; ++i) {
        matr[i] = buf + i * m;
    }
}

void reset_picture(int **picture, int n, int m) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            picture[i][j] = 0;
        }
    }
}

void put_run(int **picture, int row, int col, const int *src, int len) {
    for (int k = 0; k < len; ++k) {
        picture[row][col + k] = src[k];
    }
}

void put_col(int **picture, int col, const int *src, int len) {
    for (int k = 0; k < len; ++k) {
        picture[k][col] = src[k];
    }
}

void draw_frame(int **picture, const int *frame_w, const int *frame_h) {
    put_run(picture, 0, 0, frame_w, M);
    put_run(picture, 7, 0, frame_w, M);
    put_run(picture, 14, 0, frame_w, M);
    put_col(picture, 0, frame_h, N);
    put_col(picture, 6, frame_h, N);
    put_col(picture, 12, frame_h, N);
}

void draw_sun(int **picture, int sun[][5]) {
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 5; ++j) {
            picture[1 + i][7 + j] = sun[i][j];
        }
    }
}

void draw_tree(int **picture, const int *foliage, const int *trunk) {
    put_run(picture, 2, 3, foliage, 2);
    put_run(picture, 3, 2, foliage, 4);
    put_run(picture, 4, 2, foliage, 4);
    put_run(picture, 5, 3, foliage, 2);
    put_run(picture, 6, 3, trunk, 2);
    put_run(picture, 8, 3, trunk, 2);
    put_run(picture, 9, 3, trunk, 2);
    put_run(picture, 10, 2, trunk, 4);
}

void make_picture(int **picture, int n, int m) {
    int frame_w[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    int frame_h[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    int tree_trunk[] = {7, 7, 7, 7};
    int tree_foliage[] = {3, 3, 3, 3};
    int sun_data[6][5] = {{0, 6, 6, 6, 6}, {0, 0, 6, 6, 6}, {0, 0, 6, 6, 6},
                          {0, 6, 0, 0, 6}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}};
    reset_picture(picture, n, m);
    draw_frame(picture, frame_w, frame_h);
    draw_sun(picture, sun_data);
    draw_tree(picture, tree_foliage, tree_trunk);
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
