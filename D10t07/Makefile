CC       = gcc
CFLAGS   = -Wall -Werror -Wextra -std=c11
SRC      = src
BUILD    = build

.PHONY: all clean rebuild style cppcheck \
        door_struct list_test stack_test print_module \
        documentation_module bst_create_test bst_insert_test bst_traverse_test

all: door_struct list_test stack_test print_module \
     documentation_module bst_create_test bst_insert_test bst_traverse_test

$(BUILD):
	mkdir -p $(BUILD)

drsr: door_struct
	./build/Quest_1
door_struct: | $(BUILD)
	$(CC) $(CFLAGS) $(SRC)/dmanager_module.c -o $(BUILD)/Quest_1

list_test: | $(BUILD)
	$(CC) $(CFLAGS) $(SRC)/list.c $(SRC)/list_test.c -o $(BUILD)/Quest_2

stack_test: | $(BUILD)
	$(CC) $(CFLAGS) $(SRC)/stack.c $(SRC)/stack_test.c -o $(BUILD)/Quest_3

print_module: | $(BUILD)
	$(CC) $(CFLAGS) $(SRC)/print_module.c $(SRC)/main_module_entry_point.c \
	    -o $(BUILD)/Quest_4
documentation_module: | $(BUILD)
	$(CC) $(CFLAGS) -DDOCUMENTATION_MODULE $(SRC)/documentation_module.c $(SRC)/print_module.c \
	    $(SRC)/main_module_entry_point.c -o $(BUILD)/Quest_5

bst_create_test: | $(BUILD)
	$(CC) $(CFLAGS) $(SRC)/bst.c $(SRC)/bst_create_test.c -o $(BUILD)/Quest_6

bst_insert_test: | $(BUILD)
	$(CC) $(CFLAGS) $(SRC)/bst.c $(SRC)/bst_insert_test.c -o $(BUILD)/Quest_7

bst_traverse_test: | $(BUILD)
	$(CC) $(CFLAGS) $(SRC)/bst.c $(SRC)/bst_traverse_test.c -o $(BUILD)/Quest_8

clean:
	rm -rf $(BUILD) $(SRC)/*.o

rebuild: clean all

style:
	cp -f materials/linters/.clang-format $(SRC)/.clang-format
	clang-format -n $(SRC)/*.c $(SRC)/*.h

cppcheck:
	cppcheck --enable=all --language=c $(SRC)/
