CC = gcc
INC=./
SRC=./
OUT=out

TARGET= app
CFLAGS = -Wall -Werror -Wextra -std=c11 -I $(INC)
CALL = $(wildcard $(SRC)/*.c)
COBJ = $(CALL:$(SRC)/%.c=$(OUT)/%.o)

run: out $(TARGET)
	./$(TARGET)

$(TARGET): $(COBJ)
	$(CC) $(COBJ) -o $(TARGET)

$(OUT)/%.o: $(SRC)/%.c
	$(CC) $(CFLAGS) -o $@ -c $^


form:
	clang-format -i *.c
check:
	@cppcheck --enable=all --suppress=missingIncludeSystem main.c

valgrind: out $(TARGET)
	@valgrind --tool=memcheck --leak-check=yes ./$(TARGET) $(a) $(b)


out: 
	mkdir -p $(OUT)

clean:
	rm -rf $(OUT) $(TARGET)