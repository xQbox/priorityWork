#include <stdio.h>

#include "../data_libs/data_io.h"
#include "decision.h"

int main() {
    double *data = NULL;
    int n = 0;
    int rc = read_size(&n);
    if (rc == SUCCESS) {
        rc = create_data(&data, n);
    }
    if (rc == SUCCESS) {
        input(data, n);
    }
    if (rc == SUCCESS) {
        printf("%s", make_decision(data, n) ? "YES" : "NO");
    } else {
        printf("ERROR");
    }
    free_data(data);
    return rc;
}
