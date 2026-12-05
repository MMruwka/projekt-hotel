CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -Iinclude -pthread

UTILS = src/utils/ipc.c src/utils/logger.c src/utils/error.c
TARGETS = bin/main bin/kierownik bin/recepcja bin/obsluga_pieter bin/obsluga_tech bin/kucharz bin/klient

all: dirs $(TARGETS)

dirs:
	mkdir -p bin logs

bin/%: src/%.c $(UTILS)
	$(CC) $(CFLAGS) $< $(UTILS) -o $@

clean:
	rm -rf bin/* logs/*.txt