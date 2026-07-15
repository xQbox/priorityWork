#include <stdio.h>

#include "s21_string.h"

#define SUCCESS 0
#define ERROR 1
#define MAX_TEXT 101

int check_key(int argc, char *argv[]);
int end_of_file(int mode);
int read_width(int *width);
void read_text(char *text, int size);
int next_word(const char *text, int from, int *start, int *end);
void put_gap(int count);
void put_chunk(const char *word, int at, int len);
void put_word(const char *word, int len, int width, int *line_len);
void format_text(const char *text, int width);

int main(int argc, char *argv[]) {
    char text[MAX_TEXT];
    int width = 0;
    int rc = check_key(argc, argv);
    if (rc == SUCCESS) {
        rc = read_width(&width);
    }
    if (rc == SUCCESS) {
        read_text(text, MAX_TEXT);
        format_text(text, width);
    } else {
        printf("n/a");
    }
    return rc;
}

int check_key(int argc, char *argv[]) {
    int rc = SUCCESS;
    if (argc != 2 || s21_strcmp(argv[1], "-w") != 0) {
        rc = ERROR;
    }
    return rc;
}

int end_of_file(int mode) {
    int c = getchar();
    return mode == 0 ? !(c == '\n') : !(c == '\n' || feof(stdin));
}

int read_width(int *width) {
    int rc = SUCCESS;
    if (scanf("%d", width) != 1 || *width <= 0) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        rc = end_of_file(0);
    }
    return rc;
}

void read_text(char *text, int size) {
    int i = 0;
    int c = getchar();
    while (c != '\n' && c != EOF && i < size - 1) {
        text[i] = (char)c;
        ++i;
        c = getchar();
    }
    text[i] = '\0';
}

int next_word(const char *text, int from, int *start, int *end) {
    int i = from;
    while (text[i] == ' ') {
        ++i;
    }
    *start = i;
    while (text[i] != '\0' && text[i] != ' ') {
        ++i;
    }
    *end = i;
    return *end > *start;
}

void put_gap(int count) {
    for (int k = 0; k < count; ++k) {
        putchar(' ');
    }
}

void put_chunk(const char *word, int at, int len) {
    for (int k = 0; k < len; ++k) {
        putchar(word[at + k]);
    }
}

// Places a word on the current line, hyphenating it across lines only when the
// word is longer than the whole line and therefore cannot be kept in one piece.
void put_word(const char *word, int len, int width, int *line_len) {
    int at = 0;
    int rest = len;
    while (rest > 0) {
        int gap = (*line_len > 0) ? 1 : 0;
        int room = width - *line_len - gap;
        if (rest <= room) {
            put_gap(gap);
            put_chunk(word, at, rest);
            *line_len += gap + rest;
            rest = 0;
        } else if (len > width && room >= 2) {
            put_gap(gap);
            put_chunk(word, at, room - 1);
            putchar('-');
            at += room - 1;
            rest -= room - 1;
            putchar('\n');
            *line_len = 0;
        } else if (*line_len > 0) {
            putchar('\n');
            *line_len = 0;
        } else {
            put_chunk(word, at, rest);
            *line_len += rest;
            rest = 0;
        }
    }
}

void format_text(const char *text, int width) {
    int i = 0;
    int line_len = 0;
    int start = 0;
    int end = 0;
    while (next_word(text, i, &start, &end)) {
        put_word(text + start, end - start, width, &line_len);
        i = end;
    }
}
