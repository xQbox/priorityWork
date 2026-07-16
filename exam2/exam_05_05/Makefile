TARGET ?= app
CC = gcc
INC = ./
OUT = ./out
SRC = ./

CFLAGS = -Wall -Werror -Wextra -std=c11 -I $(INC)
CALL = $(wildcard $(SRC)/*.c)
COBJ = $(CALL:$(SRC)/%.c=$(OUT)/%.o)

run: out $(TARGET)
	@./$(TARGET)

$(TARGET): $(COBJ)
	$(CC) $(COBJ) -o $@ 

$(OUT)/%.o: $(SRC)/%.c
	$(CC) $(CFLAGS) -o $@ -c $^


.PHONY: clean out

out:
	mkdir -p $(OUT)

clean:
	rm -rf $(OUT) $(TARGET)