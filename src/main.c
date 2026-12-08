#include "core/core.h"
#include "error/io_err.h"
#include "ignore/ignore.h"
#include "ignore/ignore_global_space.h"
#include "ignore/utils/ignore_io.h"
#include "utils/file_names/file_names.h"
#include "utils/memory/memory.h"
#include <assert.h>
#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  if (argc < 3) {
    printf("Usage: tasse <TEMPLATE> <TARGET>\n     | tasse <TEMPLATE> <TARGET> <NAME>\n     | tasse -l <TEMPLATE>\n");
    return 1;
  }

  char *target = argv[2];

  if (!strcmp("-l", argv[1])) {
    return list_vars(target);
  }

  char *src = argv[1];
  char *name = argc == 3 ? file_name(src) : argv[3];
  char *fullpath [[gnu::cleanup(clean_char)]] =
          file_concat(src, ".tasseignore");

  IgnoreSpace *space [[gnu::cleanup(clean_ignore_space)]] =
          ignore_from_file(fullpath, ioerr_set);
  if (space == nullptr) {
    print_and_exit();
  } else {
    ignore_global_set(space);
  }

  struct stat st1, st2;
  if (stat(target, &st1) == -1) {
    perror(APP_NAME ": error opening target");
    return 1;
  }

  char *target_fullpath [[gnu::cleanup(clean_char)]] =
          file_concat(target, name);

  if (stat(src, &st1) == -1) {
    perror(APP_NAME ": error opening source directory");
    return 1;
  }

  if (stat(target, &st2) == -1) {
    perror(APP_NAME ": error opening source directory");
    return 1;
  }

  if (st1.st_dev == st2.st_dev && st1.st_ino == st2.st_ino) {
    fprintf(stderr,
            APP_NAME
            ": trying to copy the template [%s] to the template directory [%s]: stopping\n",
            src, target);
    return 1;
  }

  if (!stat(target_fullpath, &st2)) {
    fprintf(stderr,
            APP_NAME ": the target directory [%s] already exists: stopping\n",
            target_fullpath);
    return 1;
  }

  if (st1.st_dev == st2.st_dev && st1.st_ino == st2.st_ino) {
    fprintf(stderr,
            APP_NAME
            ": the template directory [%s] and the target directory [%s] are the same files: stopping\n",
            src, target_fullpath);
    return 1;
  }

  int ret = cp(src, target_fullpath);

  return ret;
}
