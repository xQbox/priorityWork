#include "s21_string.h"

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 1
#define FAIL 0

void s21_strlen_test(void);
void s21_strcmp_test(void);
void s21_strcpy_test(void);
void s21_strcat_test(void);
void s21_strchr_test(void);
void s21_strstr_test(void);

int strings_are_equal(const char *first_string, const char *second_string);
void print_test_result(int result);
void run_strlen_case(const char *input, size_t expected);
void run_strcmp_case(const char *first_string, const char *second_string, int expected);
void run_strcpy_case(const char *input);
void run_strcat_case(const char *destination, const char *source, const char *expected);
void run_strchr_case(const char *input, int character, int expected_index);
void run_strstr_case(const char *haystack, const char *needle, int expected_index);

int main(void) {
    s21_strlen_test();
    s21_strcmp_test();
    s21_strcpy_test();
    s21_strcat_test();
    s21_strchr_test();
    s21_strstr_test();

    return 0;
}

void s21_strlen_test(void) {
    printf("s21_strlen_test\n");
    run_strlen_case("School 21", 9);
    run_strlen_case("", 0);
    run_strlen_case("a b\n", 4);
}

void s21_strcmp_test(void) {
    printf("s21_strcmp_test\n");
    run_strcmp_case("same", "same", 0);
    run_strcmp_case("abc", "abd", -1);
    run_strcmp_case("", "a", -97);
}

void s21_strcpy_test(void) {
    printf("s21_strcpy_test\n");
    run_strcpy_case("copy this");
    run_strcpy_case("");
    run_strcpy_case("one character: !");
}

void s21_strcat_test(void) {
    printf("s21_strcat_test\n");
    run_strcat_case("School", " 21", "School 21");
    run_strcat_case("", "text", "text");
    run_strcat_case("edge", "", "edge");
}

void s21_strchr_test(void) {
    printf("s21_strchr_test\n");
    run_strchr_case("find a character", 'a', 5);
    run_strchr_case("not here", 'z', -1);
    run_strchr_case("edge", '\0', 4);
}

void s21_strstr_test(void) {
    printf("s21_strstr_test\n");
    run_strstr_case("find a substring", "a sub", 5);
    run_strstr_case("not here", "missing", -1);
    run_strstr_case("edge", "", 0);
}

int strings_are_equal(const char *first_string, const char *second_string) {
    return s21_strcmp(first_string, second_string) == 0;
}

void print_test_result(int result) { printf("%s\n", result == SUCCESS ? "SUCCESS" : "FAIL"); }

void run_strlen_case(const char *input, size_t expected) {
    size_t result = s21_strlen(input);

    printf("input: \"%s\"\noutput: %zu\n", input, result);
    print_test_result(result == expected);
}

void run_strcmp_case(const char *first_string, const char *second_string, int expected) {
    int result = s21_strcmp(first_string, second_string);

    printf("input: \"%s\", \"%s\"\noutput: %d\n", first_string, second_string, result);
    print_test_result(result == expected);
}

void run_strcpy_case(const char *input) {
    char result[128];
    char *return_value = s21_strcpy(result, input);

    printf("input: \"%s\"\noutput: \"%s\"\n", input, result);
    print_test_result(return_value == result && strings_are_equal(result, input));
}

void run_strcat_case(const char *destination, const char *source, const char *expected) {
    char result[128];
    char *return_value = NULL;

    s21_strcpy(result, destination);
    return_value = s21_strcat(result, source);

    printf("input: \"%s\", \"%s\"\noutput: \"%s\"\n", destination, source, result);
    print_test_result(return_value == result && strings_are_equal(result, expected));
}

void run_strchr_case(const char *input, int character, int expected_index) {
    char *result = s21_strchr(input, character);
    int actual_index = result == NULL ? -1 : (int)(result - input);

    printf("input: \"%s\", %d\noutput: %d\n", input, character, actual_index);
    print_test_result(actual_index == expected_index);
}

void run_strstr_case(const char *haystack, const char *needle, int expected_index) {
    char *result = s21_strstr(haystack, needle);
    int actual_index = result == NULL ? -1 : (int)(result - haystack);

    printf("input: \"%s\", \"%s\"\noutput: %d\n", haystack, needle, actual_index);
    print_test_result(actual_index == expected_index);
}
