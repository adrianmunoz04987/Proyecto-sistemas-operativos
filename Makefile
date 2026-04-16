CC=gcc
CFLAGS=-Wall -Wextra -pthread -Iinclude

SRC=src/main.c src/camion.c src/sincronizacion.c src/planificador.c src/estadisticas.c
OUT=main

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

run:
	./$(OUT)

clean:
	rm -f $(OUT)
