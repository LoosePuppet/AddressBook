CC := gcc
EXE := app
OBJ_DIR := ./obj
SRC_DIR := ./src
LIB_DIR := ./lib
CFLAGS := -g -L $(LIB_DIR) -Wall

OBJ := $(wildcard $(OBJ_DIR)/*.o)
SRC := $(wildcard $(SRC_DIR)/*.c)
LIB := $(wildcard $(LIB_DIR)/*.so)

all: $(EXE)

$(EXE): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@ -laddressActions

$(OBJ): $(SRC)
	cd $(SRC_DIR) && $(MAKE)

clean:
	$(RM) -rv $(EXE) $(OBJ_DIR) $(LIB)
