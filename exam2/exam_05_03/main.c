#include <stdio.h>
#include <stdlib.h>
#define SUCCESS 0
#define ERROR 1

#define START_CAPACITY 8

static int read_sequence(int **out, size_t *count);
static int push_back(int **arr, size_t *size, size_t *capacity, int value);
void task(int *arr, int n);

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

void task(int *arr, int n) {
    int end_index = n - 1;
    int start_index = 0;
    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            printf(" ");
        }
        if (i % 2 == 0) {
            printf("%d", arr[start_index]);
            ++start_index;
        } else {
            printf("%d", arr[end_index]);
            --end_index;
        }
    }
}

static int push_back(int **arr, size_t *size, size_t *capacity, int value) {
    int rc = SUCCESS;

    if (*size == *capacity) {
        size_t new_capacity = (*capacity == 0) ? START_CAPACITY : *capacity * 2;
        int *tmp = realloc(*arr, new_capacity * sizeof(int));

        if (tmp == NULL) {
            rc = ERROR;
        } else {
            *arr = tmp;
            *capacity = new_capacity;
        }
    }
    if (rc == SUCCESS) {
        (*arr)[*size] = value;
        ++(*size);
    } 
    return rc;
}

static int read_sequence(int **out, size_t *count) {
    int rc = SUCCESS;
    int *arr = NULL;
    size_t size = 0;
    size_t capacity = 0;
    int value = 0;
    int scanned = 0;

    while (rc == SUCCESS && (scanned = scanf("%d", &value)) == 1 && value != -1) {
        if (value < 0) {
            rc = ERROR;
        } else {
            rc = push_back(&arr, &size, &capacity, value);
        }
    }
    if (rc == SUCCESS && scanned != 1) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        *out = arr;
        *count = size;
    } else {
        free(arr);
    }
    return rc;
}

