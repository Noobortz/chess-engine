CC = gcc

MODE ?= debug

COMMON_FLAGS = -Wall -Wextra -Wshadow -Wconversion \
			   -Wmissing-prototypes -Wpedantic \
			   -Wformat=2 -std=c11 \
			   -finput-charset=UTF-8 \
			   -fexec-charset=UTF-8

CPPFLAGS = -Iinclude -DPROJECT_ROOT="\"$(CURDIR)\""

ifeq ($(MODE),debug)
	CFLAGS = $(COMMON_FLAGS) -g -O0
else ifeq ($(MODE),release)
	CFLAGS = $(COMMON_FLAGS) -O2
else
	$(error Invalid MODE '$(MODE)'. Valid modes: debug, release, sanitize)
endif

CFLAGS += -MMD -MP

CLI_NAME = chess_cli.exe
GUI_NAME = chess_gui.py

ENG_DIR = engine
CLI_DIR = cli
GUI_DIR = gui

BLD_DIR = build/$(MODE)
EXE_DIR = bin/$(MODE)

SRC = $(wildcard $(CLI_DIR)/*.c) \
	  $(wildcard $(ENG_DIR)/*.c)

OBJ = $(SRC:%.c=$(BLD_DIR)/%.o)
DEP = $(OBJ:%.o=%.d)

EXE = $(EXE_DIR)/$(CLI_NAME)

all: $(EXE)

$(EXE): $(OBJ)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $^ -o $@

$(BLD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

cli: $(EXE)
	./$(EXE)

gui: $(EXE)
	python3 $(GUI_DIR)/$(GUI_NAME)

run: cli

clean:
	rm -rf build bin

.PHONY: all cli gui run clean

-include $(DEP)