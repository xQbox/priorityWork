#include <stdio.h>

#include "../data_libs/data_io.h"
#include "data_process.h"

int main() {
    double *data = NULL;
    int n = 0;
    int rc = read_size(&n);
    if (rc == SUCCESS) {
        rc = create_data(&data, n);
    }
    if (rc == SUCCESS) {
        input(data, n);
        rc = normalization(data, n) ? SUCCESS : ERROR;
    }
    if (rc == SUCCESS) {
        output(data, n);
    } else {
        printf("ERROR");
    }
    free_data(data);
    return rc;
}
