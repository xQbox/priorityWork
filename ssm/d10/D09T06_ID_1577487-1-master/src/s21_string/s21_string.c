#include "s21_string.h"

size_t s21_strlen(const char *string) {
    size_t length = 0;

    while (string[length] != '\0') {
        length++;
    }

    return length;
}

int s21_strcmp(const char *first_string, const char *second_string) {
    size_t i = 0;

    while (first_string[i] != '\0' && first_string[i] == second_string[i]) {
        i++;
    }

    return (unsigned char)first_string[i] - (unsigned char)second_string[i];
}

char *s21_strcpy(char *destination, const char *source) {
    size_t i = 0;

    while (source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }

    destination[i] = '\0';

    return destination;
}

char *s21_strcat(char *destination, const char *source) {
    size_t destination_length = s21_strlen(destination);
    size_t i = 0;

    while (source[i] != '\0') {
        destination[destination_length + i] = source[i];
        i++;
    }

    destination[destination_length + i] = '\0';

    return destination;
}

char *s21_strchr(const char *string, int character) {
    char *result = NULL;
    unsigned char target = (unsigned char)character;
    size_t i = 0;

    while (result == NULL) {
        if ((unsigned char)string[i] == target) {
            result = (char *)(string + i);
        } else if (string[i] == '\0') {
            break;
        }

        i++;
    }

    return result;
}

char *s21_strstr(const char *haystack, const char *needle) {
    char *result = NULL;
    size_t i = 0;

    if (haystack == NULL || needle == NULL) {
        return result;
    } else if (needle[0] == '\0') {
        result = (char *)haystack;
    }

    while (result == NULL && haystack[i] != '\0') {
        size_t j = 0;

        while (needle[j] != '\0' && haystack[i + j] == needle[j]) {
            j++;
        }

        if (needle[j] == '\0') {
            result = (char *)(haystack + i);
        }

        i++;
    }

    return result;
}
