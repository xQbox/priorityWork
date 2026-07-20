#include <stdio.h>
#include <stdlib.h>

#include "../data_libs/data_io.h"
#include "../data_libs/data_stat.h"
#include "../data_module/data_process.h"
#include "../yet_another_decision_module/decision.h"

#ifndef PROCESS_DATA
#define PROCESS_DATA normalization
#endif

int main(void) {
    double *data = NULL;
    int n = 0;
    int result_status = 0;

    printf("LOAD DATA...\n");

    if (scanf("%d", &n) == 1 && n > 0) {
        data = malloc((size_t)n * sizeof(double));
    }

    if (data != NULL) {
        input(data, n);

        printf("RAW DATA:\n\t");
        output(data, n);

        printf("\nNORMALIZED DATA:\n\t");

        if (PROCESS_DATA(data, n)) {
            output(data, n);

            printf("\nSORTED NORMALIZED DATA:\n\t");
            sort(data, n);
            output(data, n);

            printf("\nFINAL DECISION:\n\t");
            printf(make_decision(data, n) ? "YES" : "NO");
        } else {
            printf("ERROR");
        }
    } else {
        printf("ERROR");
        result_status = 1;
    }

    free(data);

    return result_status;
}
