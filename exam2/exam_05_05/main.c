#include <stdio.h>
#include <stdlib.h>
#define SUCCESS 0
#define ERROR 1
#define CAPACITY 8

int push_back(int **arr, size_t *readed_size, size_t *capacity, int value) {
    int rc = SUCCESS;
    if (*readed_size == *capacity) {
        size_t n_cap = (*capacity == 0) ? CAPACITY : (*capacity) * 2;
        int *p = realloc(*arr, sizeof(int) * n_cap);
        if (p == NULL) {
            rc = ERROR;
        } else {
            *arr = p;
            *capacity = n_cap;
        }
    }
    if (rc == SUCCESS) {
        (*arr)[(*readed_size)++] = value;
    }
    return rc;
}

int read_sequence(int **seq, size_t *n) {
    int rc = SUCCESS, scanned = 0, value = 0;
    size_t readed_size = 0, capacity = 0;
    int *arr = NULL;
    while ((rc == SUCCESS) && (scanned = scanf("%d", &value)) == 1 && value != -1) {
        if (value < 0) {
            rc = ERROR;
        } else {
            rc = push_back(&arr, &readed_size, &capacity, value);
        }
    }
    if (rc == SUCCESS && scanned != 1) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        *seq = arr;
        *n = readed_size;
    } else {
        free(arr);
    }
    return rc;
}

void task(int *arr, size_t n) {
    int end_index = n - 1;
    for (size_t i = 0; i < n / 2; ++i) {
        int tmp = arr[end_index];
        arr[end_index--] = arr[i];
        arr[i] = tmp;
    }
    for (size_t i = 0; i < n; ++i) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", arr[i]);
    }
}

int main(void) {
    int rc = 0;
    int *arr = NULL;
    size_t n = 0;
    rc = read_sequence(&arr, &n);
    if (rc == SUCCESS) {
        task(arr, n);
    }else {
        printf("n/a");
    }
    if (arr != NULL) {
        free(arr);
    }
    return rc;
}
