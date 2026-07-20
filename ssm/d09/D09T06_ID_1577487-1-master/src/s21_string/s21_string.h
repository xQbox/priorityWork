#ifndef S21_STRING_H
#define S21_STRING_H

#include <stdlib.h>

size_t s21_strlen(const char *string);
int s21_strcmp(const char *first_string, const char *second_string);
char *s21_strcpy(char *destination, const char *source);
char *s21_strcat(char *destination, const char *source);
char *s21_strchr(const char *string, int character);
char *s21_strstr(const char *haystack, const char *needle);

#endif
