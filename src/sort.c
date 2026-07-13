#include <ctype.h>
#include <limits.h>
#include <stdio.h>

#define ARRAY_SIZE 10

int input(int* data, int length);
void sort(int* data, int length);
void output(const int* data, int length);
int read_integer(int* value);
int input_finished(void);

int main(void) {
    int data[ARRAY_SIZE];
    int status = input(data, ARRAY_SIZE);

    if (status) {
        sort(data, ARRAY_SIZE);
        output(data, ARRAY_SIZE);
    } else {
        printf("n/a");
    }
    return 0;
}

int input(int* data, int length) {
    int status = 1;
    int index = 0;

    while (status && index < length) {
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

void sort(int* data, int length) {
    for (int index = 1; index < length; index++) {
        int value = data[index];
        int position = index;

        while (position > 0 && data[position - 1] > value) {
            data[position] = data[position - 1];
            position--;
        }
        data[position] = value;
    }
}

void output(const int* data, int length) {
    for (int index = 0; index < length; index++) {
        if (index > 0) {
            printf(" ");
        }
        printf("%d", data[index]);
    }
}
