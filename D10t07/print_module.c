#include "print_module.h"

#include <stdio.h>
#include <time.h>

char print_char(char ch) {
    putchar(ch);
    return ch;
}

void print_log(char (*print)(char), char *message) {
    if (print != NULL && message != NULL) {
        time_t now = time(NULL);
        const struct tm *local_time = localtime(&now);
        if (local_time != NULL) {
            char buffer[TIME_BUFFER_SIZE];
            snprintf(buffer, TIME_BUFFER_SIZE, "%s %02d:%02d:%02d %s\n", LOG_PREFIX, local_time->tm_hour,
                     local_time->tm_min, local_time->tm_sec, message);
            for (int i = 0; buffer[i] != '\0'; i++) print(buffer[i]);
        }
    }
}
