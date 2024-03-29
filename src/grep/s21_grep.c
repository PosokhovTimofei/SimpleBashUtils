#include "s21_grep.h"

int main(int argc, char *argv[]) {
  int ar = 0;
  struct Flags ops = {0, 0, 0, 0, 0, 0};
  char **patterns = NULL;
  int filecounter = 0;
  int pos = 0;
  int patterncounter = 0;

  while ((ar = getopt(argc, argv, "e:ivcln")) != -1) {
    switch (ar) {
      case 'e':
        ops.flag_e = 1;
        patterns = realloc(patterns, sizeof(char *) * (patterncounter + 1));
        patterns[patterncounter] = optarg;
        patterncounter++;
        break;
      case 'i':
        ops.flag_i = 1;
        break;
      case 'v':
        ops.flag_v = 1;
        break;
      case 'c':
        ops.flag_c = 1;
        break;
      case 'l':
        ops.flag_l = 1;
        break;
      case 'n':
        ops.flag_n = 1;
        break;
      default:
        ops.flag_e = 1;
    }
  }

  if (patterncounter == 0 && optind < argc) {
    patterns = realloc(patterns, sizeof(char *) * (patterncounter + 1));
    patterns[patterncounter++] = argv[optind++];
  }

  for (int i = optind; i < argc; i++) {
    if (i == optind) pos = i;
    filecounter++;
  }

  for (int i = pos; i < argc; i++) {
    char *name = argv[i];

    if (check_file(name)) {
      FILE *fp = fopen(name, "r");
      flag_func(fp, patterns, ops, name, patterncounter, filecounter);
      fclose(fp);
    }

    // else printf("grep: %s: No such file or directory\n", name);
  }
  free(patterns);
  return 0;
}
