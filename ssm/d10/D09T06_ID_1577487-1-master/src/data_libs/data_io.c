#include "data_io.h"

#include <stdio.h>

void input(double *data, int n) {
    int i = 0;

    while (i < n) {
        scanf("%lf", &data[i]);
        i++;
    }
}

void output(double *data, int n) {
    int i = 0;

    while (i < n) {
        printf("%.2lf", data[i]);

        if (i < n - 1) {
            printf(" ");
        }

        i++;
    }
}
