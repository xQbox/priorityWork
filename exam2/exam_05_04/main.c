#include <stdio.h>
#include <stdlib.h>
#define SUCCESS 0
#define ERROR 1
#define START_CAPACITY 8

int read_sequence(int **seq, size_t *size);
void task(int *arr, size_t n);
int main(void) {
    int rc = SUCCESS;
    int *arr = NULL;
    size_t n = 0;
    rc = read_sequence(&arr, &n);
    if (rc == SUCCESS) {
        task(arr, n);
    } else {
        printf("n/a");
    }
    if (arr != NULL) {
        free(arr);
    }
    return rc;
}

void task(int *arr, const size_t n) {
    size_t unique = 0;
    for (size_t i = 0; i < n; ++i) {
        int found = 0;
        for (size_t k = 0; k < unique && !found; ++k) {
            if (arr[i] == arr[k]) {
                found = 1;
            }
        }
        if (!found) {
            arr[unique++] = arr[i];
        }
    }
    for (size_t i = 0; i < unique; ++i) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", arr[i]);
    }
}

int push_back(int **arr, size_t *readedSize, size_t *capacity, int value) {
    int rc = SUCCESS;
    if (*readedSize == *capacity) {
        size_t n_capacity = (*capacity == 0) ? START_CAPACITY : *capacity * 2;
        int *p = NULL;
        p = realloc(*arr, sizeof(int) * (n_capacity));
        if (p != NULL) {
            (*arr) = p;
            (*arr)[(*readedSize)++] = value;
            *capacity = n_capacity;
        } else {
            rc = ERROR;
        }
    } else {
        (*arr)[(*readedSize)++] = value;
    }
    return rc;
}

int read_sequence(int **seq, size_t *size) {
    int rc = SUCCESS, scanned = 0, value = 0;
    size_t capacity = 0, readedSize = 0;
    int *arr = NULL;
    while (rc == SUCCESS && (scanned = scanf("%d", &value)) == 1 && value != -1) {
        if (value < 0) {
            rc = ERROR;
        } else {
            rc = push_back(&arr, &readedSize, &capacity, value);
        }
    }
    if (rc == SUCCESS && scanned != 1) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        *seq = arr;
        *size = readedSize;
    } else {
        free(arr);
    }
    return rc;
}