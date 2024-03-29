SRC_PATH = ../../

CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11

.PHONY: all clean

all: s21_cat

s21_cat: $(SRC_PATH)src/cat/s21_cat.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f s21_cat