#include <ctype.h>
#include <limits.h>
#include <stdio.h>

#define MAX_SIZE 10

int input(int* array, int* length, int* shift);
int read_int(int* value);
int input_end(void);
void cycle_shift(int* array, int length, int shift);
void output(const int* array, int length);

int main(void) {
    int array[MAX_SIZE];
    int length;
    int shift;

    if (input(array, &length, &shift)) {
        cycle_shift(array, length, shift);
        output(array, length);
    } else {
        printf("n/a");
    }
    return 0;
}

int input(int* array, int* length, int* shift) {
    int index = 0;
    int valid = read_int(length);

    if (valid) {
        valid = *length > 0 && *length <= MAX_SIZE;
    }
    while (valid && index < *length) {
        valid = read_int(array + index);
        index++;
    }
    if (valid) {
        valid = read_int(shift);
    }
    if (valid) {
        valid = input_end();
    }
    return valid;
}

int read_int(int* value) {
    int symbol = getchar();
    int sign = 1;
    int has_digit = 0;
    int valid = 1;
    long long magnitude = 0;
    long long limit = INT_MAX;

    while (symbol != EOF && isspace(symbol)) {
        symbol = getchar();
    }
    if (symbol == '+' || symbol == '-') {
        if (symbol == '-') {
            sign = -1;
            limit = -(long long)INT_MIN;
        }
        symbol = getchar();
    }
    while (symbol >= '0' && symbol <= '9') {
        int digit = symbol - '0';
        if (magnitude > (limit - digit) / 10) {
            valid = 0;
        } else if (valid) {
            magnitude = magnitude * 10 + digit;
        }
        has_digit = 1;
        symbol = getchar();
    }
    if (!has_digit || (symbol != EOF && !isspace(symbol))) {
        valid = 0;
    }
    if (valid) {
        *value = (int)(sign * magnitude);
    }
    return valid;
}

int input_end(void) {
    int symbol = getchar();
    int valid = 1;

    while (symbol != EOF) {
        if (!isspace(symbol)) {
            valid = 0;
        }
        symbol = getchar();
    }
    return valid;
}

void cycle_shift(int* array, int length, int shift) {
    int step = 0;

    shift %= length;
    if (shift < 0) {
        shift += length;
    }
    while (step < shift) {
        int first = *array;
        int index = 0;

        while (index < length - 1) {
            *(array + index) = *(array + index + 1);
            index++;
        }
        *(array + length - 1) = first;
        step++;
    }
}

void output(const int* array, int length) {
    int index = 0;

    while (index < length) {
        if (index > 0) {
            printf(" ");
        }
        printf("%d", *(array + index));
        index++;
    }
}
