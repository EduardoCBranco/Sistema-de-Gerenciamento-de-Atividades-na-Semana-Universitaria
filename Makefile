CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
SRC = src/main.c src/atividade.c src/abb.c src/lista.c src/fila.c src/historico.c
BIN = bin/eventos

all:
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(BIN)

clean:
	rm -rf bin/*
