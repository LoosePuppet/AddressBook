CC := gcc
EXE := app
OBJ_DIR := ./obj
SRC_DIR := ./src
LIB_DIR := ./lib
CFLAGS := -g -L $(LIB_DIR) -Wall

OBJ := $(wildcard $(OBJ_DIR)/*.o)
SRC := $(wildcard $(SRC_DIR)/*.c)
LIB := $(wildcard $(LIB_DIR)/*.so)

.PHONY: all clean

all: $(EXE)

$(EXE): $(OBJ) | $(OBJ_DIR)
	$(CC) $(CFLAGS) $^ -o $@ -laddressActions

$(OBJ_DIR): $(SRC_DIR)
	cd $(SRC_DIR) && $(MAKE)

clean:
	$(RM) -rv $(EXE) $(OBJ_DIR) $(LIB) $(LIB_DIR)/obj
