#ifndef PRINT_MODULE_H
#define PRINT_MODULE_H

#define LOG_PREFIX "[LOG]"
#define MODULE_LOAD_SUCCESS_MESSAGE "Output stream module load: success"
#define TIME_BUFFER_SIZE 256

void print_log(char (*print)(char), char *message);
char print_char(char ch);

#endif
