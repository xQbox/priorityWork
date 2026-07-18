TARGET = app
CC = gcc 
INC =./inc
OUT =./out
SRC	=./src

FLAGS = -Wall -Werror -Wextra -std=c11 -I $(INC)
ASAN = -fsanitize=address -g
DEPFLAGS = -MMD -MP
LIBS = -lncurses

ALL_C = $(wildcard $(SRC)/*.c)
ALL_OBJ = $(ALL_C:$(SRC)/%.c=$(OUT)/%.o)
ALL_DEP = $(ALL_OBJ:.o=.d)

$(TARGET): out $(ALL_OBJ)
	$(CC) $(ASAN) $(ALL_OBJ) -o $@ $(LIBS)

$(OUT)/%.o: $(SRC)/%.c
	$(CC) $(FLAGS) $(DEPFLAGS) -o $@ -c $<

-include $(ALL_DEP)

.PHONY: clean out valgrind check format form

check:
	@cppcheck --enable=all --std=c11 --suppress=missingIncludeSystem --suppress=staticFunction $(SRC)/

valgrind: $(ASAN) :=
valgrind: clean out $(TARGET)
	@valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) < patterns/glider.txt

format:
	@clang-format --dry-run --Werror $(SRC)/*.c

form:
	@clang-format -i $(SRC)/*.c

clean:
	@rm -rf $(TARGET) $(OUT)

out:
	@mkdir -p $(OUT)
	