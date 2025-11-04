CFLAGS := -I ../include -g -Wall
SRC_DIR := ./
OBJ_DIR := ../obj
LIB_DIR := ../lib
LDFLAGS := -g -L $(LIB_DIR) -Wall
EXE := ../app

SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))
LIB := $(LIB_DIR)/libaddressActions.so

.PHONY: all clean

all: $(EXE)

$(EXE): $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@ -laddressActions

$(OBJ): $(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $^ -o $@

$(OBJ_DIR):
	mkdir -p $@

clean:
	$(RM) -rv $(OBJ_DIR) $(EXE)
