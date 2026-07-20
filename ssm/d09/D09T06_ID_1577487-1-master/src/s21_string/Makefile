CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
BUILD_DIR = ../../build
STRING_SOURCES = s21_string.c s21_string_test.c

.PHONY: all clean rebuild strlen_tests strcmp_tests strcpy strcat strchr strstr full_coverage_tests \
	text_processor

all: full_coverage_tests

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

strlen_tests: $(BUILD_DIR)/Quest_6

strcmp_tests: $(BUILD_DIR)/Quest_7

strcpy: $(BUILD_DIR)/Quest_8

strcat: $(BUILD_DIR)/Quest_9

strchr: $(BUILD_DIR)/Quest_10

strstr: $(BUILD_DIR)/Quest_11

full_coverage_tests: $(BUILD_DIR)/Quest_12

$(BUILD_DIR)/Quest_6: $(STRING_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(STRING_SOURCES) -o $@

$(BUILD_DIR)/Quest_7: $(STRING_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(STRING_SOURCES) -o $@

$(BUILD_DIR)/Quest_8: $(STRING_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(STRING_SOURCES) -o $@

$(BUILD_DIR)/Quest_9: $(STRING_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(STRING_SOURCES) -o $@

$(BUILD_DIR)/Quest_10: $(STRING_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(STRING_SOURCES) -o $@

$(BUILD_DIR)/Quest_11: $(STRING_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(STRING_SOURCES) -o $@

$(BUILD_DIR)/Quest_12: $(STRING_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(STRING_SOURCES) -o $@

text_processor: $(BUILD_DIR)/Quest_13

$(BUILD_DIR)/Quest_13: text_processor.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) text_processor.c -o $@

clean:
	rm -f $(BUILD_DIR)/Quest_6 $(BUILD_DIR)/Quest_7 $(BUILD_DIR)/Quest_8 \
		$(BUILD_DIR)/Quest_9 $(BUILD_DIR)/Quest_10 $(BUILD_DIR)/Quest_11 \
		$(BUILD_DIR)/Quest_12 $(BUILD_DIR)/Quest_13

rebuild: clean all
