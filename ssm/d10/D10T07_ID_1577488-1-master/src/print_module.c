#include "print_module.h"

#include <stdio.h>
#include <time.h>

void print_text(char (*print)(char), const char *text);

void print_log(char (*print)(char), char *message) {
    time_t current_time = time(NULL);
    struct tm *time_parts = localtime(&current_time);
    char formatted_time[9] = "00:00:00";

    if (time_parts != NULL) {
        strftime(formatted_time, sizeof(formatted_time), "%H:%M:%S", time_parts);
    }

    print_text(print, Log_prefix);
    print(' ');
    print_text(print, formatted_time);
    print(' ');
    print_text(print, message);
}

void print_text(char (*print)(char), const char *text) {
    int i = 0;

    while (text[i] != '\0') {
        print(text[i]);
        i++;
    }
}

char print_char(char ch) { return (char)putchar(ch); }
