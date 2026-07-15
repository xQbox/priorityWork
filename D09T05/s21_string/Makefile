CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11

BUILD_DIR = ../../build

STRING_SRC = s21_string.c
TEST_SRC = s21_string_test.c
PROCESSOR_SRC = text_processor.c

TEST_QUESTS = $(BUILD_DIR)/Quest_6 $(BUILD_DIR)/Quest_7 $(BUILD_DIR)/Quest_8 $(BUILD_DIR)/Quest_9 \
              $(BUILD_DIR)/Quest_10 $(BUILD_DIR)/Quest_11 $(BUILD_DIR)/Quest_12
PROCESSOR_QUEST = $(BUILD_DIR)/Quest_13

all: strlen_tests strcmp_tests strcpy strcat strchr strstr full_coverage_tests text_processor

strlen_tests: $(BUILD_DIR)/Quest_6
strcmp_tests: $(BUILD_DIR)/Quest_7
strcpy: $(BUILD_DIR)/Quest_8
strcat: $(BUILD_DIR)/Quest_9
strchr: $(BUILD_DIR)/Quest_10
strstr: $(BUILD_DIR)/Quest_11
full_coverage_tests: $(BUILD_DIR)/Quest_12
text_processor: $(PROCESSOR_QUEST)

$(TEST_QUESTS): $(STRING_SRC) $(TEST_SRC) s21_string.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(STRING_SRC) $(TEST_SRC) -o $@

$(PROCESSOR_QUEST): $(STRING_SRC) $(PROCESSOR_SRC) s21_string.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(STRING_SRC) $(PROCESSOR_SRC) -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(TEST_QUESTS) $(PROCESSOR_QUEST) *.o

rebuild: clean all

.PHONY: all clean rebuild strlen_tests strcmp_tests strcpy strcat strchr strstr full_coverage_tests \
        text_processor
