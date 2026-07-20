#include <stdio.h>
#include <stdlib.h>

#include "../data_libs/data_io.h"
#include "decision.h"

int main(void) {
    double *data = NULL;
    int n = 0;

    if (scanf("%d", &n) == 1 && n > 0) {
        data = malloc((size_t)n * sizeof(double));
    }

    if (data != NULL) {
        input(data, n);
        printf(make_decision(data, n) ? "YES" : "NO");
    } else {
        printf("NO");
    }

    free(data);

    return 0;
}
