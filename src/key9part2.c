#include <stdio.h>

#define LEN 100

int input(int* buffer, int* length);
void output(const int* buffer, int length);
void sum(int* buff1, int len1, int* buff2, int len2, int* result, int* result_length);
void sub(int* buff1, int len1, int* buff2, int len2, int* result, int* result_length);
int compare(const int* buff1, int len1, const int* buff2, int len2);
void trim(int* buffer, int* length);
void reverse(int* buffer, int length);
int is_separator(int symbol);
int input_end(void);

/*
    Беззнаковая целочисленная длинная арифметика
    с использованием массивов.
    Ввод:
     * 2 длинных числа в виде массивов до 100 элементов.
     * В один элемент массива нельзя вводить число > 9.
    Вывод:
     * Результат сложения и разности чисел-массивов.
    Пример:
     * 1 9 4 4 6 7 4 4 0 7 3 7 0 9 5 5 1 6 1
       2 9

       1 9 4 4 6 7 4 4 0 7 3 7 0 9 5 5 1 9 0
       1 9 4 4 6 7 4 4 0 7 3 7 0 9 5 5 1 3 2
*/
int main(void) {
    int buff1[LEN];
    int buff2[LEN];
    int result[LEN + 1];
    int len1 = 0;
    int len2 = 0;
    int result_length = 0;
    int valid = input(buff1, &len1);

    if (valid) {
        valid = input(buff2, &len2);
    }
    if (valid) {
        valid = input_end();
    }
    if (valid) {
        trim(buff1, &len1);
        trim(buff2, &len2);
        valid = *buff1 != 0 && *buff2 != 0;
    }
    if (valid) {
        sum(buff1, len1, buff2, len2, result, &result_length);
        output(result, result_length);
        printf("\n");
        if (compare(buff1, len1, buff2, len2) >= 0) {
            sub(buff1, len1, buff2, len2, result, &result_length);
            output(result, result_length);
        } else {
            printf("n/a");
        }
    } else {
        printf("n/a");
    }
    return 0;
}

int input(int* buffer, int* length) {
    int symbol = getchar();
    int separated = 1;
    int valid = 1;

    *length = 0;
    while (valid && symbol != '\n' && symbol != EOF) {
        if (symbol >= '0' && symbol <= '9') {
            if (!separated || *length >= LEN) {
                valid = 0;
            } else {
                *(buffer + *length) = symbol - '0';
                (*length)++;
                separated = 0;
            }
        } else if (is_separator(symbol)) {
            separated = 1;
        } else {
            valid = 0;
        }
        if (valid) {
            symbol = getchar();
        }
    }
    if (*length == 0) {
        valid = 0;
    }
    return valid;
}

int input_end(void) {
    int symbol = getchar();
    int valid = 1;

    while (symbol != EOF) {
        if (symbol != '\n' && !is_separator(symbol)) {
            valid = 0;
        }
        symbol = getchar();
    }
    return valid;
}

int is_separator(int symbol) {
    int result = symbol == ' ' || symbol == '\t' || symbol == '\r' || symbol == '\v' || symbol == '\f';

    return result;
}

void trim(int* buffer, int* length) {
    int offset = 0;
    int index = 0;

    while (offset < *length - 1 && *(buffer + offset) == 0) {
        offset++;
    }
    while (offset + index < *length) {
        *(buffer + index) = *(buffer + offset + index);
        index++;
    }
    *length -= offset;
}

int compare(const int* buff1, int len1, const int* buff2, int len2) {
    int index = 0;
    int result = 0;

    if (len1 > len2) {
        result = 1;
    } else if (len1 < len2) {
        result = -1;
    }
    while (result == 0 && index < len1) {
        if (*(buff1 + index) > *(buff2 + index)) {
            result = 1;
        } else if (*(buff1 + index) < *(buff2 + index)) {
            result = -1;
        }
        index++;
    }
    return result;
}

void reverse(int* buffer, int length) {
    int left = 0;
    int right = length - 1;

    while (left < right) {
        int temporary = *(buffer + left);
        *(buffer + left) = *(buffer + right);
        *(buffer + right) = temporary;
        left++;
        right--;
    }
}

void output(const int* buffer, int length) {
    int index = 0;

    while (index < length) {
        if (index > 0) {
            printf(" ");
        }
        printf("%d", *(buffer + index));
        index++;
    }
}

void sum(int* buff1, int len1, int* buff2, int len2, int* result, int* result_length) {
    int index1 = len1 - 1;
    int index2 = len2 - 1;
    int carry = 0;

    *result_length = 0;
    while (index1 >= 0 || index2 >= 0 || carry > 0) {
        int value = carry;

        if (index1 >= 0) {
            value += *(buff1 + index1);
            index1--;
        }
        if (index2 >= 0) {
            value += *(buff2 + index2);
            index2--;
        }
        *(result + *result_length) = value % 10;
        (*result_length)++;
        carry = value / 10;
    }
    reverse(result, *result_length);
}

void sub(int* buff1, int len1, int* buff2, int len2, int* result, int* result_length) {
    int index1 = len1 - 1;
    int index2 = len2 - 1;
    int borrow = 0;

    *result_length = 0;
    while (index1 >= 0) {
        int value = *(buff1 + index1) - borrow;

        if (index2 >= 0) {
            value -= *(buff2 + index2);
            index2--;
        }
        if (value < 0) {
            value += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        *(result + *result_length) = value;
        (*result_length)++;
        index1--;
    }
    reverse(result, *result_length);
    trim(result, result_length);
}
