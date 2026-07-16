#define _GNU_SOURCE
#include <stdio.h>
#include <math.h>
#define SUCCESS 0
#define ERROR 1

static inline int check_number(double *arr);
int end_of_translation(int mode);
int input_number(double *arr, int n, int mode);

int main(void) {
    int rc = SUCCESS;
    double arr = 0.0;
    rc = input_number(&arr, 1, 1);
    if (rc == SUCCESS) {
        double V = 4.0/3.0 * M_PI * pow(arr, 3);
        printf("%0.1lf", 21500.0 * V);
    } else {
        printf("n/a");
    }
    return rc;
}

static inline int check_number(double *arr) {
    return  ((*arr > 0) && (*arr - 1e-10 > 0)); 
}

int end_of_translation(int mode) {
    int c = getchar();
    return mode == 0 ? (c == '\n') : (c == '\n' || feof(stdin));
}

int input_number(double *arr, int n, int mode) {
    int rc = SUCCESS;
    for (int i = 0; i < n && rc == SUCCESS; ++i) {
        if ((scanf("%lf", arr) != 1) && rc == SUCCESS) {
            rc = ERROR;
        } 
    }
    if (rc == SUCCESS) {
        rc = !end_of_translation(mode);
    }
    if (rc == SUCCESS) {
        rc = !check_number(arr);
    }
    return rc;
}