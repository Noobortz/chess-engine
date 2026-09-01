CC = gcc

MODE ?= debug

COMMON_FLAGS = -Wall -Wextra -Wshadow -Wconversion \
               -Wmissing-prototypes -Wpedantic \
               -Wformat=2 -std=c11 \
               -finput-charset=UTF-8 \
               -fexec-charset=UTF-8

CPPFLAGS = -Iinclude \
           -I. \
           -DPROJECT_ROOT="\"$(CURDIR)\"" \
           -DPOSITIONS_FOLDER="\"tests\""

ifeq ($(MODE),debug)
    CFLAGS = $(COMMON_FLAGS) -g -O0
else ifeq ($(MODE),release)
    CFLAGS = $(COMMON_FLAGS) -O2
else
    $(error Invalid MODE '$(MODE)'. Valid modes: debug, release)
endif

CFLAGS += -MMD -MP

# --------------------------------------------------

CLI_NAME = chess_cli.exe
DLL_NAME = chess_engine.dll
GUI_NAME = main.py

# --------------------------------------------------

SRC_DIR = src
API_DIR = api
CLI_DIR = cli
GUI_DIR = gui

BLD_DIR = build/$(MODE)
EXE_DIR = bin/$(MODE)

PYTHON = C:\Users\noobo.NOOBORTS\AppData\Local\Programs\Python\Python314\python.exe

# --------------------------------------------------

MODULES = \
    debug \
    eval \
    io \
    movegen \
    position \
    search \
    session \
    util

# --------------------------------------------------

ENGINE_SRC = \
    $(foreach dir,$(MODULES),$(wildcard $(SRC_DIR)/$(dir)/*.c)) \
    $(wildcard $(API_DIR)/*.c)

CLI_SRC = \
    $(wildcard $(CLI_DIR)/*.c)

SRC = \
    $(ENGINE_SRC) \
    $(CLI_SRC)

# --------------------------------------------------

OBJ = \
    $(patsubst $(SRC_DIR)/%.c,$(BLD_DIR)/%.o,$(filter $(SRC_DIR)/%,$(SRC))) \
    $(patsubst $(API_DIR)/%.c,$(BLD_DIR)/api/%.o,$(filter $(API_DIR)/%,$(SRC))) \
    $(patsubst $(CLI_DIR)/%.c,$(BLD_DIR)/cli/%.o,$(filter $(CLI_DIR)/%,$(SRC)))

ENGINE_OBJ = \
    $(patsubst $(SRC_DIR)/%.c,$(BLD_DIR)/%.o,$(filter $(SRC_DIR)/%,$(ENGINE_SRC))) \
    $(patsubst $(API_DIR)/%.c,$(BLD_DIR)/api/%.o,$(filter $(API_DIR)/%,$(ENGINE_SRC)))

DEP = $(OBJ:.o=.d)

# --------------------------------------------------

EXE = $(EXE_DIR)/$(CLI_NAME)
DLL = $(EXE_DIR)/$(DLL_NAME)

# --------------------------------------------------

all: $(EXE)

# --------------------------------------------------

$(EXE): $(OBJ)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $^ -o $@

# --------------------------------------------------

$(DLL): $(ENGINE_OBJ)
	@mkdir -p $(dir $@)
	$(CC) -shared -o $@ $^

# --------------------------------------------------

$(BLD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BLD_DIR)/api/%.o: $(API_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BLD_DIR)/cli/%.o: $(CLI_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# --------------------------------------------------

dll: $(DLL)

cli: $(EXE)
	./$(EXE)

gui: $(EXE)
	$(PYTHON) $(GUI_DIR)/$(GUI_NAME)

run: cli

# --------------------------------------------------

clean:
	rm -rf build bin

# --------------------------------------------------

.PHONY: all dll cli gui run clean

# --------------------------------------------------

-include $(DEP)