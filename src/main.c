#include "core/core.h"
#include "error/io_err.h"
#include "ignore/ignore.h"
#include "ignore/utils/ignore_io.h"
#include "utils/file_names.h"
#include <assert.h>
#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  if (argc != 3) {
    printf("Usage: tasse <DIRECTORY> <TARGET>\n");
    return 1;
  }

  char *src = argv[1];
  char *target = argv[2];
  char *name = file_name(src);
  char *fullpath = file_concat(src, ".tasseignore");

  IgnoreSpace *space = ignore_from_file(fullpath, ioerr_set);
  if (space == nullptr) {
    print_and_exit();
  } else {
    core_set_space(space);
  }

  free(fullpath);

  struct stat st1, st2;
  if (stat(target, &st1) == -1) {
    perror("Error opening target");
    ignore_safe_free(space);

    return 1;
  }

  char *target_fullpath = file_concat(target, name);

  if (stat(src, &st1) == -1) {
    perror("Error opening source directory");
    ignore_safe_free(space);
    free(target_fullpath);
    return 1;
  }

  if (stat(target, &st2) == -1) {
    perror("Error opening source directory");
    ignore_safe_free(space);
    free(target_fullpath);
    return 1;
  }

  if (st1.st_dev == st2.st_dev && st1.st_ino == st2.st_ino) {
    fprintf(stderr,
            "Trying to copy the template [%s] to the template directory [%s]: stopping\n",
            src, target);
    ignore_safe_free(space);
    free(target_fullpath);
    return 1;
  }

  if (!stat(target_fullpath, &st2)) {
    fprintf(stderr, "The target directory [%s] already exists: stopping\n",
            target_fullpath);
    ignore_safe_free(space);
    free(target_fullpath);
    return 1;
  }

  if (st1.st_dev == st2.st_dev && st1.st_ino == st2.st_ino) {
    fprintf(stderr,
            "The template directory [%s] and the target directory [%s] are the same files: stopping\n",
            src, target_fullpath);
    ignore_safe_free(space);
    free(target_fullpath);
    return 1;
  }

  int ret = cp(src, target_fullpath);

  ignore_safe_free(space);
  free(target_fullpath);

  return ret;
}
