CC= gcc
INC= ./
OUT= ./out
SRC= ./
TARGET = app

CFLAGS = -Wall -Werror -Wextra -std=c11 -I $(INC)

ALL_C=$(wildcard $(SRC)/*.c)
ALL_OBJ=$(ALL_C:$(SRC)/%.c=$(OUT)/%.o)

run: $(TARGET)
	@./$(TARGET)

$(TARGET): out $(ALL_OBJ)
	$(CC) $(ALL_OBJ) -o $(TARGET) -lm

$(OUT)/%.o: $(SRC)/%.c
	$(CC) $(CFLAGS) -o $@ -c $^

.PHONY: clean out

out:
	mkdir -p $(OUT)
clean:
	rm -rf $(OUT) $(TARGET)