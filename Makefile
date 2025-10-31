CC := gcc
SRC_DIR := ./src
OBJ_DIR := ./obj

SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))

app: $(OBJ)
	$(CC) -g $^ -o $@

$(OBJ): $(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) -I include -g -c $^ -o $@

$(OBJ_DIR):
	mkdir -p $@

clean:
	$(RM) -rv $(OBJ_DIR) app
