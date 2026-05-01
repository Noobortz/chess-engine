CC = gcc
CFLAGS = -Wall -Wextra -Wshadow -Wconversion -Wmissing-prototypes -finput-charset=UTF-8 \
		 -fexec-charset=UTF-8 -Wpedantic -Wformat=2 -std=c11 -g -MMD -MP -Iinclude

CLI_NAME = chess_cli.exe
GUI_NAME = chess_gui.py

ENG_DIR = engine
CLI_DIR = cli
GUI_DIR = gui

BLD_DIR = build
EXE_DIR = bin

SRC = $(wildcard $(CLI_DIR)/*.c) \
	  $(wildcard $(ENG_DIR)/*.c)
OBJ = $(SRC:%.c=$(BLD_DIR)/%.o)
DEP = $(OBJ:%.o=%.d)

all: $(EXE_DIR)/$(CLI_NAME)

$(EXE_DIR)/$(CLI_NAME): $(OBJ)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $^ -o $@

$(BLD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
	
gui: ./$(EXE_DIR)/$(CLI_NAME)
	python3 $(GUI_DIR)/$(GUI_NAME)

cli: ./$(EXE_DIR)/$(CLI_NAME)
	./$(EXE_DIR)/$(CLI_NAME)

run: cli

clean:
	rm -rf $(BLD_DIR) $(EXE_DIR)

.PHONY: all gui cli run clean

-include $(DEP)