#include "s21_string.h"

size_t s21_strlen(const char *str) {
    size_t length = 0;
    while (str[length] != '\0') {
        ++length;
    }
    return length;
}

int s21_strcmp(const char *str1, const char *str2) {
    size_t i = 0;
    while (str1[i] != '\0' && str1[i] == str2[i]) {
        ++i;
    }
    return (int)(unsigned char)str1[i] - (int)(unsigned char)str2[i];
}

char *s21_strcpy(char *restrict dest, const char *restrict src) {
    size_t i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        ++i;
    }
    dest[i] = '\0';
    return dest;
}

char *s21_strcat(char *restrict dest, const char *restrict src) {
    s21_strcpy(dest + s21_strlen(dest), src);
    return dest;
}

char *s21_strchr(const char *str, int c) {
    char *result = NULL;
    char target = (char)c;
    size_t i = 0;
    int finished = 0;
    while (finished == 0) {
        if (str[i] == target) {
            result = (char *)(str + i);
            finished = 1;
        } else if (str[i] == '\0') {
            finished = 1;
        } else {
            ++i;
        }
    }
    return result;
}

char *s21_strstr(const char *haystack, const char *needle) {
    char *result = NULL;
    size_t needle_len = s21_strlen(needle);
    size_t i = 0;
    int finished = 0;
    while (finished == 0) {
        size_t j = 0;
        while (j < needle_len && haystack[i + j] == needle[j]) {
            ++j;
        }
        if (j == needle_len) {
            result = (char *)(haystack + i);
            finished = 1;
        } else if (haystack[i] == '\0') {
            finished = 1;
        } else {
            ++i;
        }
    }
    return result;
}
