CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
LDFLAGS = -lm

BUILD_DIR = ../../build
DATA_LIBS_DIR = ../data_libs
DATA_MODULE_DIR = ../data_module
DECISION_DIR = ../yet_another_decision_module

MAIN_SRC = main_executable_module.c
DATA_IO_SRC = $(DATA_LIBS_DIR)/data_io.c
DATA_STAT_SRC = $(DATA_LIBS_DIR)/data_stat.c
DATA_PROCESS_SRC = $(DATA_MODULE_DIR)/data_process.c
DECISION_SRC = $(DECISION_DIR)/decision.c

SRCS = $(MAIN_SRC) $(DATA_IO_SRC) $(DATA_STAT_SRC) $(DATA_PROCESS_SRC) $(DECISION_SRC)
OBJS = $(SRCS:.c=.o)
HEADERS = $(DATA_LIBS_DIR)/data_io.h $(DATA_LIBS_DIR)/data_stat.h $(DATA_MODULE_DIR)/data_process.h \
          $(DECISION_DIR)/decision.h

# data_stat is linked from the static library, data_process stays an ordinary object
STATIC_OBJS = $(MAIN_SRC:.c=.o) $(DATA_IO_SRC:.c=.o) $(DATA_PROCESS_SRC:.c=.o) $(DECISION_SRC:.c=.o)
# data_process is loaded from the shared library, so it is not linked in
DYNAMIC_OBJS = $(DATA_IO_SRC:.c=.o) $(DATA_STAT_SRC:.c=.o) $(DECISION_SRC:.c=.o)

STATIC_LIB = $(BUILD_DIR)/data_stat.a
DYNAMIC_LIB = $(BUILD_DIR)/data_process.so

QUEST_3 = $(BUILD_DIR)/Quest_3
QUEST_4 = $(BUILD_DIR)/Quest_4
QUEST_5 = $(BUILD_DIR)/Quest_5

all: $(QUEST_3)

$(QUEST_3): $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(OBJS) -o $(QUEST_3) $(LDFLAGS)

data_stat.a: $(STATIC_LIB)

$(STATIC_LIB): $(DATA_STAT_SRC:.c=.o) | $(BUILD_DIR)
	ar rcs $(STATIC_LIB) $(DATA_STAT_SRC:.c=.o)

build_with_static: $(STATIC_LIB) $(STATIC_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(STATIC_OBJS) $(STATIC_LIB) -o $(QUEST_4) $(LDFLAGS)

data_process.so: $(DYNAMIC_LIB)

$(DYNAMIC_LIB): $(DATA_PROCESS_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -fPIC -shared $(DATA_PROCESS_SRC) -o $(DYNAMIC_LIB) $(LDFLAGS)

# -DDYNAMIC_LIB switches main_executable_module over to dlopen, so the module is
# compiled separately here; -rdynamic exports data_stat to the loaded library and
# -rpath $ORIGIN lets dlopen find data_process.so next to the executable
build_with_dynamic: $(DYNAMIC_LIB) $(DYNAMIC_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DDYNAMIC_LIB $(MAIN_SRC) $(DYNAMIC_OBJS) -o $(QUEST_5) \
	-rdynamic -Wl,-rpath,'$$ORIGIN' -ldl $(LDFLAGS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(OBJS) $(STATIC_LIB) $(DYNAMIC_LIB) $(QUEST_3) $(QUEST_4) $(QUEST_5)

rebuild: clean all

.PHONY: all clean rebuild data_stat.a data_process.so build_with_static build_with_dynamic
