#ifndef S21_GREP_H
#define S21_GREP_H
#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10000

struct Flags {
  int flag_i;
  int flag_e;
  int flag_n;
  int flag_c;
  int flag_l;
  int flag_v;
};
void flag_func(FILE *file, char **patterns, struct Flags ops, char *name,
               int pattern_count, int filecounter);
int check_file(char *name);

#endif
