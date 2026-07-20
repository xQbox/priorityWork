CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
BUILD_DIR = ../build

.PHONY: all clean rebuild door_struct list_test stack_test print_module documentation_module \
	bst_create_test bst_insert_test bst_traverse_test

all: door_struct list_test stack_test print_module documentation_module bst_create_test \
	bst_insert_test bst_traverse_test

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

door_struct: $(BUILD_DIR)/Quest_1

$(BUILD_DIR)/Quest_1: dmanager_module.c door_struct.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) dmanager_module.c -o $@

list_test: $(BUILD_DIR)/Quest_2

$(BUILD_DIR)/Quest_2: list.c list.h list_test.c door_struct.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) list.c list_test.c -o $@

stack_test: $(BUILD_DIR)/Quest_3

$(BUILD_DIR)/Quest_3: stack.c stack.h stack_test.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) stack.c stack_test.c -o $@

print_module: $(BUILD_DIR)/Quest_4

$(BUILD_DIR)/Quest_4: main_module_entry_point.c print_module.c print_module.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) main_module_entry_point.c print_module.c -o $@

documentation_module: $(BUILD_DIR)/Quest_5

$(BUILD_DIR)/Quest_5: main_module_entry_point.c print_module.c print_module.h \
		documentation_module.c documentation_module.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DDOCUMENTATION_MODULE main_module_entry_point.c print_module.c \
		documentation_module.c -o $@

bst_create_test: $(BUILD_DIR)/Quest_6

$(BUILD_DIR)/Quest_6: bst.c bst.h bst_create_test.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) bst.c bst_create_test.c -o $@

bst_insert_test: $(BUILD_DIR)/Quest_7

$(BUILD_DIR)/Quest_7: bst.c bst.h bst_insert_test.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) bst.c bst_insert_test.c -o $@

bst_traverse_test: $(BUILD_DIR)/Quest_8

$(BUILD_DIR)/Quest_8: bst.c bst.h bst_traverse_test.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) bst.c bst_traverse_test.c -o $@

clean:
	rm -rf $(BUILD_DIR)

rebuild: clean all
