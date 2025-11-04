EXE := app
OBJ_DIR := ./obj
SRC_DIR := ./src
LIB_DIR := ./lib
CFLAGS := -g -L $(LIB_DIR) -Wall

SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))
LIB := $(wildcard $(LIB_DIR)/*.so)

.PHONY: all clean

all: $(EXE)

$(EXE): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@ -laddressActions

$(OBJ): $(OBJ_DIR)

$(OBJ_DIR): $(SRC_DIR)
	cd $(LIB_DIR) && $(MAKE)
	cd $(SRC_DIR) && $(MAKE)

clean:
	$(RM) -rv $(EXE) $(OBJ_DIR) $(LIB) $(LIB_DIR)/obj
