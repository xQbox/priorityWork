#include "s21_string.h"

#include <stdio.h>

#define BUFFER_SIZE 64

void s21_strlen_test(void);
void s21_strcmp_test(void);
void s21_strcpy_test(void);
void s21_strcat_test(void);
void s21_strchr_test(void);
void s21_strstr_test(void);

const char *verdict(int passed);
const char *show(const char *p);
int sign(int value);

int main() {
    s21_strlen_test();
    s21_strcmp_test();
    s21_strcpy_test();
    s21_strcat_test();
    s21_strchr_test();
    s21_strstr_test();
    return 0;
}

const char *verdict(int passed) { return passed ? "SUCCESS" : "FAIL"; }

const char *show(const char *p) { return p == NULL ? "(null)" : p; }

int sign(int value) {
    int result = 0;
    if (value > 0) {
        result = 1;
    } else if (value < 0) {
        result = -1;
    }
    return result;
}

void s21_strlen_test(void) {
    const char *cases[] = {"hello", "", "a", "abc\0def", "with spaces and 42"};
    size_t expected[] = {5, 0, 1, 3, 18};
    size_t count = sizeof(expected) / sizeof(expected[0]);

    printf("--- s21_strlen_test ---\n");
    for (size_t i = 0; i < count; ++i) {
        size_t actual = s21_strlen(cases[i]);
        printf("input: \"%s\" | output: %zu | expected: %zu | %s\n", cases[i], actual, expected[i],
               verdict(actual == expected[i]));
    }
}

void s21_strcmp_test(void) {
    const char *left[] = {"abc", "abc", "abd", "", "abc", "Abc"};
    const char *right[] = {"abc", "abd", "abc", "", "ab", "abc"};
    int expected[] = {0, -1, 1, 0, 1, -1};
    size_t count = sizeof(expected) / sizeof(expected[0]);

    printf("--- s21_strcmp_test ---\n");
    for (size_t i = 0; i < count; ++i) {
        int actual = s21_strcmp(left[i], right[i]);
        printf("input: \"%s\" and \"%s\" | output: %d | expected sign: %d | %s\n", left[i], right[i], actual,
               expected[i], verdict(sign(actual) == expected[i]));
    }
}

void s21_strcpy_test(void) {
    const char *cases[] = {"hello", "", "a", "a string that overwrites the previous one", "abc"};
    size_t count = sizeof(cases) / sizeof(cases[0]);
    char buffer[BUFFER_SIZE];

    printf("--- s21_strcpy_test ---\n");
    for (size_t i = 0; i < count; ++i) {
        char *returned = s21_strcpy(buffer, cases[i]);
        int passed = returned == buffer && s21_strcmp(buffer, cases[i]) == 0;
        printf("input: \"%s\" | output: \"%s\" | expected: \"%s\" | %s\n", cases[i], buffer, cases[i],
               verdict(passed));
    }
}

void s21_strcat_test(void) {
    const char *heads[] = {"Hello, ", "", "abc", "42", "tail"};
    const char *tails[] = {"world!", "abc", "", " and more", ""};
    const char *expected[] = {"Hello, world!", "abc", "abc", "42 and more", "tail"};
    size_t count = sizeof(expected) / sizeof(expected[0]);
    char buffer[BUFFER_SIZE];

    printf("--- s21_strcat_test ---\n");
    for (size_t i = 0; i < count; ++i) {
        s21_strcpy(buffer, heads[i]);
        char *returned = s21_strcat(buffer, tails[i]);
        int passed = returned == buffer && s21_strcmp(buffer, expected[i]) == 0;
        printf("input: \"%s\" and \"%s\" | output: \"%s\" | expected: \"%s\" | %s\n", heads[i], tails[i],
               buffer, expected[i], verdict(passed));
    }
}

void s21_strchr_test(void) {
    const char *cases[] = {"hello", "hello", "hello", "", "hello"};
    int symbols[] = {'l', 'z', '\0', 'a', 'h'};
    int offsets[] = {2, -1, 5, -1, 0};
    size_t count = sizeof(offsets) / sizeof(offsets[0]);

    printf("--- s21_strchr_test ---\n");
    for (size_t i = 0; i < count; ++i) {
        char *actual = s21_strchr(cases[i], symbols[i]);
        char *expected = offsets[i] < 0 ? NULL : (char *)cases[i] + offsets[i];
        printf("input: \"%s\" and symbol %d | output: \"%s\" | expected: \"%s\" | %s\n", cases[i], symbols[i],
               show(actual), show(expected), verdict(actual == expected));
    }
}

void s21_strstr_test(void) {
    const char *haystacks[] = {"hello world", "hello", "hello", "aaab", "abc"};
    const char *needles[] = {"world", "z", "", "aab", "abcd"};
    int offsets[] = {6, -1, 0, 1, -1};
    size_t count = sizeof(offsets) / sizeof(offsets[0]);

    printf("--- s21_strstr_test ---\n");
    for (size_t i = 0; i < count; ++i) {
        char *actual = s21_strstr(haystacks[i], needles[i]);
        char *expected = offsets[i] < 0 ? NULL : (char *)haystacks[i] + offsets[i];
        printf("input: \"%s\" and \"%s\" | output: \"%s\" | expected: \"%s\" | %s\n", haystacks[i],
               needles[i], show(actual), show(expected), verdict(actual == expected));
    }
}
