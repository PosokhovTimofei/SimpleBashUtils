#include "s21_grep.h"

void flag_func(FILE *file, char **patterns, struct Flags ops, char *name,
               int pattern_count, int filecounter) {
  regex_t patt[pattern_count];
  regmatch_t match[1];
  int search;
  int count_c = 0;
  int line_number = 0;
  int l = 0;
  char buffer[MAX];

  if (ops.flag_l) {
    ops.flag_e = 0;
    ops.flag_n = 0;
    ops.flag_v = 0;
  }

  if (ops.flag_c) {
    ops.flag_e = 0;
    ops.flag_n = 0;
  }

  if (ops.flag_v) ops.flag_e = 0;

  for (int i = 0; i < pattern_count; i++) {
    regcomp(&patt[i], patterns[i], ops.flag_i ? REG_ICASE : 0);
  }

  while (fgets(buffer, MAX, file) != NULL) {
    line_number++;
    int matched = 0;

    for (int i = 0; i < pattern_count; i++) {
      search = regexec(&patt[i], buffer, 1, match, ops.flag_i ? REG_ICASE : 0);
      if (search == 0) {
        l = 1;
        count_c++;
        matched = 1;
        break;
      }
    }

    if (search != 0 && ops.flag_v && !ops.flag_c) {
      if (filecounter > 1) printf("%s:", name);
      if (ops.flag_n) printf("%d:", line_number);
      if (strchr(buffer, '\n') == NULL) strcat(buffer, "\n");
      printf("%s", buffer);
    }

    if ((matched && !ops.flag_v && !ops.flag_c && !ops.flag_l)) {
      if (filecounter > 1) printf("%s:", name);
      if (ops.flag_n) printf("%d:", line_number);
      if (strchr(buffer, '\n') == NULL) strcat(buffer, "\n");
      printf("%s", buffer);
    }
  }

  if (ops.flag_v && ops.flag_c) {
    if (filecounter > 1) printf("%s:", name);
    printf("%d\n", line_number - count_c);
  }

  for (int i = 0; i < pattern_count; i++) {
    regfree(&patt[i]);
  }

  if (ops.flag_c && !ops.flag_v) {
    if (filecounter > 1) printf("%s:", name);
    if (ops.flag_l && l)
      printf("1\n");
    else if (ops.flag_l && !l)
      printf("0\n");
    else
      printf("%d\n", count_c);
  }

  // if (ops.flag_v && !ops.flag_l && !ops.flag_c && !ops.flag_n && !ops.flag_e
  // && !ops.flag_i) printf("\n");
  if (ops.flag_l && l) printf("%s\n", name);
}

int check_file(char *name) {
  int flag = 1;
  FILE *fp = fopen(name, "r");
  if (fp == NULL) flag = 0;
  fclose(fp);
  return flag;
}
