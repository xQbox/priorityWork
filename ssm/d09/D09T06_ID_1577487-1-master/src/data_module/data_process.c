#include "data_process.h"

#include <math.h>

#include "../data_libs/data_stat.h"

int normalization(double *data, int n) {
    int result = 1;
    double max_value = max(data, n);
    double min_value = min(data, n);
    double size = max_value - min_value;

    if (fabs(size) > EPS) {
        int i = 0;

        while (i < n) {
            data[i] = (data[i] - min_value) / size;
            i++;
        }
    } else {
        result = 0;
    }

    return result;
}
