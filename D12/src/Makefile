TARGET = app
CC = gcc 
INC =./inc
OUT =./out
SRC	=./src

FLAGS = -Wall -Werror -Wextra -std=c11 -I $(INC) 
ASAN = -fsanitize=address -g

ALL_C = $(wildcard $(SRC)/*.c)
ALL_OBJ = $(ALL_C:$(SRC)/%.c=$(OUT)/%.o)

$(TARGET): out $(ALL_OBJ)
	$(CC) $(ASAN) $(ALL_OBJ) -o $@

$(OUT)/%.o: $(SRC)/%.c
	$(CC) $(FLAGS) -o $@ -c $^

.PHONY: clean out valgrind check

check:
	@cppcheck --enable=all --suppress=missingIncludeSystem src/

valgrind: $(ASAN) := 
valgrind: clean out $(TARGET)
	@valgrind --tool=memcheck --leak-check=yes  ./$(TARGET)
	
clean:
	@rm -rf $(TARGET) $(OUT) 

out:
	@mkdir -p $(OUT)

