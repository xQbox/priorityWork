#include "data_stat.h"

double max(double *data, int n) {
    double result = data[0];
    int i = 1;

    while (i < n) {
        if (data[i] > result) {
            result = data[i];
        }

        i++;
    }

    return result;
}

double min(double *data, int n) {
    double result = data[0];
    int i = 1;

    while (i < n) {
        if (data[i] < result) {
            result = data[i];
        }

        i++;
    }

    return result;
}

double mean(double *data, int n) {
    double sum = 0.0;
    int i = 0;

    while (i < n) {
        sum += data[i];
        i++;
    }

    return sum / n;
}

double variance(double *data, int n) {
    double data_mean = mean(data, n);
    double sum = 0.0;
    int i = 0;

    while (i < n) {
        double difference = data[i] - data_mean;

        sum += difference * difference;
        i++;
    }

    return sum / n;
}

void sort(double *data, int n) {
    int i = 0;

    while (i < n - 1) {
        int j = 0;

        while (j < n - i - 1) {
            if (data[j] > data[j + 1]) {
                double temporary = data[j];

                data[j] = data[j + 1];
                data[j + 1] = temporary;
            }

            j++;
        }

        i++;
    }
}
