#include <stdio.h>
#include <string.h>

void catFile(const char *filename, int numberLines, int numberNonBlank,
             int showDollar, int squeeze, int expandTabs, int tess, int ess) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Ошибка при открытии файла");
    return;
  }

  int line_number = 1;
  int c;
  int is_empty_line = 1;

  while ((c = fgetc(file)) != EOF) {
    if (is_empty_line && numberLines) {
      fprintf(stdout, "%6d\t", line_number);
      line_number++;
      is_empty_line = 0;
    }

    if ((numberNonBlank || numberLines) && c != '\n' && is_empty_line == 1) {
      fprintf(stdout, "%6d\t", line_number);
      is_empty_line = 0;
      line_number++;
    }

    if (c == '\n' && ess) {
      fputc('$', stdout);
    }

    if (showDollar) {
      if (c == '\n') {
        fprintf(stdout, "$");
      }
    }

    if (squeeze) {
      if (is_empty_line) {
        while ((c = fgetc(file)) == '\n') {
        }

        ungetc(c, file);

        if ((c = fgetc(file)) == '\n') {
          is_empty_line = 1;
          continue;
        } else {
          fputc('\n', stdout);
          is_empty_line = 0;
        }
      }
    }

    if (tess && c == '\t') {
      fprintf(stdout, "^|");
      continue;
    }

    if (expandTabs) {
      if (c < 32 && c != '\n') {
        fputc('^', stdout);
        fputc(c + '@', stdout);
        continue;
      } else if (c >= 127 && c != 'n') {
        printf("M-");
      }
    }

    if (c == '\n') {
      is_empty_line = 1;
    } else {
      is_empty_line = 0;
    }

    fputc(c, stdout);
  }

  fclose(file);
}

int main(int argc, char *argv[]) {
  int numberLines = 0;
  int numberNonBlank = 0;
  int showDollar = 0;
  int squeeze = 0;
  int expandTabs = 0;
  int tess = 0;
  int ess = 0;

  if (argc < 2) {
    printf(
        "Использование: %s [-n] [-b] [-e] [-s] [-t] [--number-nonblank] "
        "<файл1> <файл2> ... <файлN> [> output]\n",
        argv[0]);
    return 1;
  }

  // const char *outputFilename = NULL;

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      if (strcmp(argv[i], "-n") == 0 ||
          strcmp(argv[i], "--number-nonblank") == 0) {
        numberLines = 1;
      } else if (strcmp(argv[i], "-b") == 0 ||
                 strcmp(argv[i], "--number") == 0) {
        numberNonBlank = 1;
      } else if (strcmp(argv[i], "-e") == 0) {
        showDollar = 1;
      } else if (strcmp(argv[i], "-s") == 0 ||
                 strcmp(argv[i], "--squeeze-blank") == 0) {
        squeeze = 1;
      } else if (strcmp(argv[i], "-t") == 0) {
        expandTabs = 1;
      } else if (strcmp(argv[i], "-T") == 0) {
        tess = 1;
      } else if (strcmp(argv[i], "-E") == 0) {
        ess = 1;
      } else {
        printf("Неизвестная опция: %s\n", argv[i]);
        return 1;
      }
    } else {
      catFile(argv[i], numberLines, numberNonBlank, showDollar, squeeze,
              expandTabs, tess, ess);
    }
  }

  return 0;
}
