#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define ERROR 1


void create_arr(int **arr, int n);
int dot_mul(const int *arr_first, const int *arr_second, int n);
int input_array(int *arr, int n, int mode);

int main(void) {
    int rc = SUCCESS;
    int n = 0;
    int *arr_f = NULL;
    int *arr_s = NULL; 
    rc = input_array(&n, 1, 1);
    if (rc == SUCCESS) {
        create_arr(&arr_f, n);
        if (arr_f != NULL) 
            rc = input_array(arr_f, n, 1);
        else 
            rc = ERROR;
    } 
    if (rc == SUCCESS) {
        create_arr(&arr_s, n);
        if (arr_s != NULL) {
            rc = input_array(arr_s, n, 1);
        } else {
            rc = ERROR;
        }
    }
    if (rc == SUCCESS) {
        printf("%d", dot_mul(arr_f, arr_s, n));     
    } else {
        printf("n/a");
    }
    free(arr_f);
    free(arr_s);
    return rc;
}

int dot_mul(const int *arr_first, const int *arr_second, int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += (arr_first[i] * arr_second[i]);
    }
    return sum;
}   

void create_arr(int **arr, int n) {
    int *p = malloc(sizeof(int) * n);
    if (p != NULL) {
        *arr = p;
        p = NULL;
    }
}

static inline int end_of_translation(int mode) {
    int c = getchar();
    return mode == 0 ? (c == '\n') : (c == '\n' || feof(stdin));
}

static inline int check_number(int n) { 
    return (n > 0);
}

int input_array(int *arr, int n, int mode) {
    int rc = SUCCESS;
    for (int i = 0; i < n && rc == SUCCESS; ++i) {
        if ((scanf("%d", &arr[i]) != 1) && rc == SUCCESS) {
            rc = ERROR;
        }
    }
    if (rc == SUCCESS) {
        rc = !end_of_translation(mode);
    }
    if (rc == SUCCESS) {
        rc = !check_number(*arr);
    }
    return rc;
}
