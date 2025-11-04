CC := gcc
CFLAGS := -I ./include -g -Wall
LDFLAGS := -g
SRC_DIR := ./src
OBJ_DIR := ./obj
EXE := app

SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))

.PHONY: all clean

all: $(EXE)

$(EXE): $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

$(OBJ): $(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $^ -o $@

$(OBJ_DIR):
	mkdir -p $@

clean:
	$(RM) -rv $(OBJ_DIR) $(EXE)
