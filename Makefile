# Makefile para Super Trunfo em C
CC := gcc
CFLAGS := -Wall -Wextra -O2 -std=c99
BIN_DIR := bin

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

novato: $(BIN_DIR)
	$(CC) $(CFLAGS) src/novato.c -o $(BIN_DIR)/novato

aventureiro: $(BIN_DIR)
	$(CC) $(CFLAGS) src/aventureiro.c -o $(BIN_DIR)/aventureiro

mestre: $(BIN_DIR)
	$(CC) $(CFLAGS) src/mestre.c -o $(BIN_DIR)/mestre

all: novato aventureiro mestre

clean:
	rm -rf $(BIN_DIR)
