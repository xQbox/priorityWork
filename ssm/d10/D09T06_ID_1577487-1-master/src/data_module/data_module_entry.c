#include <stdio.h>
#include <stdlib.h>

#include "../data_libs/data_io.h"
#include "data_process.h"

int main(void) {
    double *data = NULL;
    int n = 0;

    if (scanf("%d", &n) == 1 && n > 0) {
        data = malloc((size_t)n * sizeof(double));
    }

    if (data != NULL) {
        input(data, n);

        if (normalization(data, n)) {
            output(data, n);
        } else {
            printf("ERROR");
        }
    } else {
        printf("ERROR");
    }

    free(data);

    return 0;
}
