#include <stdio.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 100

int strings_are_equal(const char *first_string, const char *second_string);
int input_text(int *width, char *text);
int contains_word(const char *text);
void append_character(char *line, int *line_length, char character);
void append_word_part(char *line, int *line_length, const char *word, int length);
void output_completed_line(char *line, int *line_length);
void format_text(const char *text, int width);

int main(int argc, char **argv) {
    int is_success = argc == 2 && strings_are_equal(argv[1], "-w");
    int width = 0;
    char text[MAX_TEXT_LENGTH + 2];

    if (is_success) {
        is_success = input_text(&width, text);
    }

    if (is_success) {
        format_text(text, width);
    } else {
        printf("n/a");
    }

    return is_success ? 0 : 1;
}

int strings_are_equal(const char *first_string, const char *second_string) {
    int result = 1;
    int i = 0;

    while (result && (first_string[i] != '\0' || second_string[i] != '\0')) {
        if (first_string[i] != second_string[i]) {
            result = 0;
        }

        i++;
    }

    return result;
}

int input_text(int *width, char *text) {
    int is_success = scanf("%d", width) == 1 && *width > 0;

    if (is_success && getchar() != '\n') {
        is_success = 0;
    }

    if (is_success && fgets(text, MAX_TEXT_LENGTH + 2, stdin) == NULL) {
        is_success = 0;
    }

    if (is_success) {
        int i = 0;

        while (text[i] != '\0' && text[i] != '\n') {
            i++;
        }

        if (text[i] != '\n' || i > MAX_TEXT_LENGTH) {
            is_success = 0;
        } else {
            text[i] = '\0';
            is_success = contains_word(text);
        }
    }

    return is_success;
}

int contains_word(const char *text) {
    int result = 0;
    int i = 0;

    while (!result && text[i] != '\0') {
        if (text[i] != ' ') {
            result = 1;
        }

        i++;
    }

    return result;
}

void append_character(char *line, int *line_length, char character) {
    line[*line_length] = character;
    (*line_length)++;
}

void append_word_part(char *line, int *line_length, const char *word, int length) {
    int i = 0;

    while (i < length) {
        append_character(line, line_length, word[i]);
        i++;
    }
}

void output_completed_line(char *line, int *line_length) {
    line[*line_length] = '\0';
    printf("%s\n", line);
    *line_length = 0;
}

void format_text(const char *text, int width) {
    char line[MAX_TEXT_LENGTH + 1];
    int line_length = 0;
    int position = 0;

    while (text[position] != '\0') {
        int word_start = 0;
        int word_length = 0;
        int consumed = 0;

        while (text[position] == ' ') {
            position++;
        }

        word_start = position;

        while (text[position] != '\0' && text[position] != ' ') {
            word_length++;
            position++;
        }

        while (consumed < word_length) {
            int remaining_word = word_length - consumed;
            int separator_length = line_length > 0 ? 1 : 0;
            int available = width - line_length - separator_length;

            if (remaining_word <= available) {
                if (separator_length > 0) {
                    append_character(line, &line_length, ' ');
                }

                append_word_part(line, &line_length, text + word_start + consumed, remaining_word);
                consumed += remaining_word;
            } else if (word_length <= width || available < 2) {
                if (line_length > 0) {
                    output_completed_line(line, &line_length);
                } else {
                    append_character(line, &line_length, text[word_start + consumed]);
                    consumed++;

                    if (consumed < word_length) {
                        output_completed_line(line, &line_length);
                    }
                }
            } else {
                int part_length = available - 1;

                if (separator_length > 0) {
                    append_character(line, &line_length, ' ');
                }

                append_word_part(line, &line_length, text + word_start + consumed, part_length);
                append_character(line, &line_length, '-');
                consumed += part_length;
                output_completed_line(line, &line_length);
            }
        }
    }

    if (line_length > 0) {
        line[line_length] = '\0';
        printf("%s", line);
    }
}
