#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>

#define NMAX 30

int input(int* data, int* length);
double mean(const int* data, int length);
double variance(const int* data, int length, double mean_value);
int suitable(int value, double mean_value, double deviation);
int search(const int* data, int length);
int read_integer(int* value);
int input_finished(void);

int main(void) {
    int data[NMAX];
    int length = 0;
    int status = input(data, &length);

    if (status) {
        printf("%d", search(data, length));
    } else {
        printf("n/a");
    }
    return 0;
}

int input(int* data, int* length) {
    int status = read_integer(length);
    int index = 0;

    if (status) {
        status = *length > 0 && *length <= NMAX;
    }
    while (status && index < *length) {
        status = read_integer(data + index);
        index++;
    }
    if (status) {
        status = input_finished();
    }
    return status;
}

int read_integer(int* value) {
    int symbol = getchar();
    int negative = 0;
    int found = 0;
    int valid = 1;
    int result = 0;
    int limit = -INT_MAX;

    while (symbol != EOF && isspace(symbol)) symbol = getchar();
    if (symbol == '+' || symbol == '-') {
        negative = symbol == '-';
        if (negative) limit = INT_MIN;
        symbol = getchar();
    }
    while (symbol != EOF && !isspace(symbol)) {
        if (symbol >= '0' && symbol <= '9') {
            int digit = symbol - '0';
            found = 1;
            if (valid && result >= limit / 10) {
                result *= 10;
                if (result >= limit + digit) {
                    result -= digit;
                } else {
                    valid = 0;
                }
            } else {
                valid = 0;
            }
        } else {
            valid = 0;
        }
        symbol = getchar();
    }
    if (!found) valid = 0;
    if (valid) *value = negative ? result : -result;
    return valid;
}

int input_finished(void) {
    int symbol = getchar();

    while (symbol != EOF && isspace(symbol)) symbol = getchar();
    return symbol == EOF;
}

double mean(const int* data, int length) {
    double sum = 0.0;

    for (int index = 0; index < length; index++) {
        sum += data[index];
    }
    return sum / length;
}

double variance(const int* data, int length, double mean_value) {
    double sum = 0.0;

    for (int index = 0; index < length; index++) {
        double difference = data[index] - mean_value;
        sum += difference * difference;
    }
    return sum / length;
}

int suitable(int value, double mean_value, double deviation) {
    int result = value != 0 && value % 2 == 0;

    result = result && value >= mean_value;
    result = result && value <= mean_value + 3.0 * deviation;
    return result;
}

int search(const int* data, int length) {
    double mean_value = mean(data, length);
    double deviation = sqrt(variance(data, length, mean_value));
    int result = 0;
    int index = 0;

    while (index < length && result == 0) {
        if (suitable(data[index], mean_value, deviation)) {
            result = data[index];
        }
        index++;
    }
    return result;
}
