#include <ctype.h>
#include <limits.h>
#include <stdio.h>

#define NMAX 10

void input(int* buffer, int* length);
void output(int* buffer, int length);
int sum_numbers(int* buffer, int length);
int find_numbers(int* buffer, int length, int number, int* numbers);
int has_even(int* buffer, int length);
int even_sum_fits(int* buffer, int length);
int read_integer(int* value);
int input_finished(void);

int main(void) {
    int buffer[NMAX];
    int numbers[NMAX];
    int length = 0;

    input(buffer, &length);
    if (length > 0 && has_even(buffer, length) && even_sum_fits(buffer, length)) {
        int number = sum_numbers(buffer, length);
        int count = find_numbers(buffer, length, number, numbers);
        printf("%d\n", number);
        output(numbers, count);
    } else {
        printf("n/a");
    }
    return 0;
}

void input(int* buffer, int* length) {
    int status = read_integer(length);
    int index = 0;

    if (status) {
        status = *length > 0 && *length <= NMAX;
    }
    while (status && index < *length) {
        status = read_integer(buffer + index);
        index++;
    }
    if (status) {
        status = input_finished();
    }
    if (!status) {
        *length = 0;
    }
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

void output(int* buffer, int length) {
    for (int index = 0; index < length; index++) {
        if (index > 0) {
            printf(" ");
        }
        printf("%d", buffer[index]);
    }
}

int sum_numbers(int* buffer, int length) {
    long long sum = 0;

    for (int index = 0; index < length; index++) {
        if (buffer[index] != 0 && buffer[index] % 2 == 0) {
            sum += buffer[index];
        }
    }
    return (int)sum;
}

int find_numbers(int* buffer, int length, int number, int* numbers) {
    int count = 0;

    for (int index = 0; index < length; index++) {
        if (buffer[index] != 0 && (long long)number % buffer[index] == 0) {
            numbers[count] = buffer[index];
            count++;
        }
    }
    return count;
}

int has_even(int* buffer, int length) {
    int result = 0;
    int index = 0;

    while (index < length && !result) {
        result = buffer[index] != 0 && buffer[index] % 2 == 0;
        index++;
    }
    return result;
}

int even_sum_fits(int* buffer, int length) {
    long long sum = 0;

    for (int index = 0; index < length; index++) {
        if (buffer[index] != 0 && buffer[index] % 2 == 0) {
            sum += buffer[index];
        }
    }
    return sum >= INT_MIN && sum <= INT_MAX;
}
