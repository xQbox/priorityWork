#include <stdio.h>
#include <stdlib.h>
#define SUCCESS 0
#define ERROR 1

int read_array(int *a, int n, int m);
void sort_array(int *a, int n);
void print_array(const int *a, int n);
int free_array(void *p);
int create_array(int **array, int n);
int end_of_file(int mode);

int main() {
    int *array = NULL;
    int n = 0;
    int rc = read_array(&n, 1, 0);
    if (rc == SUCCESS && n <= 0) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        rc = create_array(&array, n);
    }
    if (rc == SUCCESS) {
        rc = read_array(array, n, 1);
    }
    if (rc == SUCCESS) {
        sort_array(array, n);
        print_array(array, n);
    } else {
        printf("n/a");
    }
    free_array(array);
    return rc;
}

int create_array(int **array, int n) {
    int rc = SUCCESS;
    int *p = malloc(sizeof(int) * n);
    if (p == NULL) {
        rc = ERROR;
    } else {
        *array = p;
    }
    return rc;
}

int end_of_file(int mode) {
    int c = getchar();
    return mode == 0 ? !(c == '\n') : !(c == '\n' || feof(stdin));
}

int read_array(int *a, int n, int m) {
    int flag = SUCCESS;
    for (int i = 0; i < n && flag == SUCCESS; ++i) {
        if (scanf("%d", &a[i]) != 1) {
            flag = ERROR;
        }
    }
    if (flag == SUCCESS) {
        flag = end_of_file(m);
    }
    return flag;
}

void sort_array(int *a, int n) {
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - 1 - i; ++j)
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
}

void print_array(const int *a, int n) {
    for (int i = 0; i < n - 1; ++i) {
        printf("%d ", a[i]);
    }
    printf("%d", a[n - 1]);
}

int free_array(void *p) {
    int rc = SUCCESS;
    if (p == NULL) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        free(p);
    }
    return rc;
}
