CC=gcc
CFLAGS= -Wall -Wextra -Werror -pedantic-errors -std=c11 -g 

all: s21_grep 

rebuild: clean s21_grep

s21_grep: s21_grep.o s21_grep_func.o
	$(CC) s21_grep.o s21_grep_func.o -o s21_grep

s21_grep.o: s21_grep.c 
	$(CC) $(CFLAGS) -c s21_grep.c 

s21_grep_func.o:
	$(CC) $(CFLAGS) -c s21_grep_func.c

clean:
	rm *.o s21_grep