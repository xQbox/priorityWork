CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
BUILD_DIR = ../../build

MAIN = main_executable_module.c
DATA_IO = ../data_libs/data_io.c
DATA_STAT = ../data_libs/data_stat.c
DATA_PROCESS = ../data_module/data_process.c
DECISION = ../yet_another_decision_module/decision.c
COMMON_SOURCES = $(MAIN) $(DATA_IO) $(DATA_PROCESS) $(DECISION)

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
    SHARED_FLAGS = -dynamiclib -Wl,-install_name,@rpath/data_process.so
    RPATH_FLAGS = -Wl,-rpath,@executable_path
else
    SHARED_FLAGS = -shared -Wl,-soname,data_process.so
    RPATH_FLAGS = -Wl,-rpath,'$$ORIGIN'
endif

.PHONY: all clean rebuild build_with_static build_with_dynamic

all: $(BUILD_DIR)/Quest_3

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/Quest_3: $(COMMON_SOURCES) $(DATA_STAT) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(COMMON_SOURCES) $(DATA_STAT) -lm -o $@

data_stat.a: $(BUILD_DIR)/data_stat.a

$(BUILD_DIR)/data_stat.o: $(DATA_STAT) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/data_stat.a: $(BUILD_DIR)/data_stat.o
	ar rcs $@ $<

build_with_static: $(BUILD_DIR)/Quest_4

$(BUILD_DIR)/Quest_4: $(COMMON_SOURCES) $(BUILD_DIR)/data_stat.a | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(COMMON_SOURCES) $(BUILD_DIR)/data_stat.a -lm -o $@

data_process.so: $(BUILD_DIR)/data_process.so

$(BUILD_DIR)/data_process.so: $(DATA_PROCESS) $(DATA_STAT) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -fPIC $(SHARED_FLAGS) $(DATA_PROCESS) $(DATA_STAT) -lm -o $@

build_with_dynamic: $(BUILD_DIR)/Quest_5

$(BUILD_DIR)/Quest_5: $(MAIN) $(DATA_IO) $(DECISION) $(BUILD_DIR)/data_process.so | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DPROCESS_DATA=normalization $(MAIN) $(DATA_IO) $(DECISION) \
		$(BUILD_DIR)/data_process.so \
		$(RPATH_FLAGS) -lm -o $@

clean:
	rm -rf $(BUILD_DIR)

rebuild: clean all
