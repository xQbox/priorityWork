TARGET 	?= app
i 		?= maxmin.c
a 		?= ""
b 		?= ""

MAXFUNCSIZE = 42


CC		=gcc
ASAN	= -fsanitize=address -g
FLAGS	= -Wall -Werror -Wextra -std=c11 -I $(INC)/ $(ASAN)
LDLIBS 	= -lm

FORMAT_CONFIG = ../materials/linters/.clang-format

OUT		=./out
SRC		=.
INC		=.

ALL_C = $(wildcard $(SRC)/$(i))
ALL_OBJ = $(ALL_C:$(SRC)/%.c=$(OUT)/%.o)

run: clean out $(TARGET) 
	@./$(TARGET) $(a) $(b)
	
out:
	mkdir -p $(OUT)

$(TARGET): $(ALL_OBJ)
	$(CC) $(ASAN) -o $(TARGET) $(ALL_OBJ) $(LDLIBS)
	
$(OUT)/%.o: $(SRC)/%.c
	$(CC) $(FLAGS) -o $@ -c $^

.PHONY: clean form check valgrind nwi info start ft test

# new_week_individual
nwi: form ft check valgrind 

start: 
	git checkout -b develop
	cp ./../materials/linters/.clang-format .
	git add ../.gitignore
	git commit -m "develop: .gitignore added"
	
check:
	@if command -v cppcheck >/dev/null 2>&1; then \
		cppcheck --enable=all --error-exitcode=1 --suppress=missingIncludeSystem $(i); \
	elif command -v clang >/dev/null 2>&1; then \
		clang --analyze -Wall -Werror -Wextra -std=c11 -I $(INC)/ -o /dev/null $(i); \
	else \
		echo "Не найден статический анализатор cppcheck или clang" >&2; \
		exit 1; \
	fi

form:
	@clang-format --style=file:$(FORMAT_CONFIG) -n --Werror $(SRC)/*.c

valgrind: ASAN :=
valgrind: $(TARGET)
	@if command -v valgrind >/dev/null 2>&1; then \
		valgrind --tool=memcheck --leak-check=yes --error-exitcode=1 ./$(TARGET) $(a) $(b); \
	elif command -v leaks >/dev/null 2>&1; then \
		leaks -atExit -- ./$(TARGET) $(a) $(b); \
	else \
		echo "Не найден инструмент проверки памяти valgrind или leaks" >&2; \
		exit 1; \
	fi

# four_two
ft:
	@status=0; \
	for i in $(ALL_C); do \
		awk '{ \
			for (j = 1; j <= length($$0); j++) { \
				char = substr($$0, j, 1); \
				if (char == "{") { \
					level++; \
					if (level == 1) { \
						block_start = NR ":" j; \
						count = 0; \
					} \
				} else if (char == "}") { \
					if (level == 1 && count > 42) { \
						printf "\033[31mБлок от %s до %d:%d содержит %d символов \\n\033[0m\n", block_start, NR, j, count; \
						failed = 1; \
					} \
					level--; \
				} \
			} \
			if (level > 0) { \
				count++; \
			} \
		} \
			END { exit failed } \
		' $$i || status=1; \
	done; \
	exit $$status

test:
	@bash ./../run_tests.sh
	
clean:
	rm -rf $(OUT) $(TARGET)
