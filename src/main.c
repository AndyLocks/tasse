/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "core/core.h"
#include "error/io_err.h"
#include "ignore/ignore.h"
#include "ignore/ignore_global_space.h"
#include "ignore/utils/ignore_io.h"
#include "input.h"
#include "utils/colors.h"
#include "utils/file_names/file_names.h"
#include "utils/io/io.h"
#include "utils/ltjar/ltjar.h"
#include "utils/memory/memory.h"
#include <assert.h>
#include <bits/getopt_core.h>
#include <dirent.h>
#include <getopt.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define jarloc(size) ltjar_alloc(jar, size)
#define jaradd(ptr) ltjar_addpr(jar, ptr)
#define USAGE_AND_EXIT()                                                       \
  __extension__({                                                              \
    printf("%s", usage_message);                                               \
    return 0;                                                                  \
  })

static const struct option long_options[] = {
  { "help", no_argument, nullptr, 'h' },
  { "list", no_argument, nullptr, 'l' },
  { "input", no_argument, nullptr, 'i' },
  { "use-default", no_argument, nullptr, 'c' },
  { nullptr, 0, nullptr, 0 }
};

static const char *usage_message =
        "Usage: tasse <TEMPLATE> <TARGET>\n"
        "     | tasse [FLAGS] <TEMPLATE> <TARGET> <NAME>\n"
        "     |\n"
        "     | FLAGS:\n"
        "     |   -c --use-default\n"
        "     |     use the default ~/.tasse directory (~/.tasse/<TEMPLATE>)\n"
        "     |   -l --list\n"
        "     |     list all variables in the <TEMPLATE>\n"
        "     |   -i --input\n"
        "     |\n"
        "     | tasse -l <TEMPLATE>\n";

int main(int argc, char *argv[])
{
  int arg;
  bool list = false;
  bool use_default = false;
  bool input = false;
  for (int i = 0;
       (arg = getopt_long(argc, argv, "hlci", long_options, nullptr)) != -1;
       i++) {
    if (arg == 'h') {
      if (i == 0)
        USAGE_AND_EXIT();
    } else if (arg == 'l')
      list = true;
    else if (arg == 'i')
      input = true;
    else if (arg == 'c')
      use_default = true;
  }

  LTJar *jar [[gnu::cleanup(clean_ltjar)]] = ltjar_new();

  int remains = argc - optind;
  char *src;

  if (remains < 1)
    USAGE_AND_EXIT();

  if (use_default)
    src = jaradd(file_concat(jaradd(file_concat(getenv("HOME"), ".tasse")),
                             argv[2]));
  else
    src = argv[optind];

  if (list)
    return list_vars(src);

  if (remains < 2)
    USAGE_AND_EXIT();

  char *target = argv[optind + 1];
  char *name = remains == 3 ? argv[optind + 2] : file_name(src);
  char *fullpath = jaradd(file_concat(src, ".tasseignore"));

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

  char *target_fullpath = jaradd(file_concat(target, name));

  if (stat(src, &st1) == -1) {
    perror(APP_NAME ": error opening source directory");
    return 1;
  }

  if (stat(target, &st2) == -1) {
    perror(APP_NAME ": error opening source directory");
    return 1;
  }

  if (st1.st_dev == st2.st_dev && st1.st_ino == st2.st_ino) {
    if (isatty(STDOUT_FILENO))
      fprintf(stderr,
              APP_NAME
              ": trying to copy the template " SET_BOLD("%s") " to the template directory " SET_BOLD(
                      "%s") ": " SET_YELLOW("stopping") "\n",
              src, target);
    else

      fprintf(stderr,
              APP_NAME
              ": trying to copy the template [%s] to the template directory [%s]: stopping\n",
              src, target);
    return 1;
  }

  if (!stat(target_fullpath, &st2)) {
    if (isatty(STDOUT_FILENO))
      fprintf(stderr,
              APP_NAME
              ": the target directory " SET_BOLD("%s") " " SET_UNDERLINE(
                      "already exists") ": " SET_YELLOW("stopping") "\n",
              target_fullpath);
    else
      fprintf(stderr,
              APP_NAME ": the target directory [%s] already exists: stopping\n",
              target_fullpath);
    return 1;
  }

  if (st1.st_dev == st2.st_dev && st1.st_ino == st2.st_ino) {
    if (isatty(STDOUT_FILENO))
      fprintf(stderr,
              APP_NAME
              ": the template directory " SET_BOLD("%s") " and the target directory " SET_BOLD(
                      "%s") " are the same files: " SET_YELLOW("stopping") "\n",
              src, target_fullpath);
    else
      fprintf(stderr,
              APP_NAME
              ": the template directory [%s] and the target directory [%s] are the same files: stopping\n",
              src, target_fullpath);
    return 1;
  }

  if (input) {
    int ret = _input(src);
    if (ret)
      return ret;
  }

  int ret = cp(src, target_fullpath);

  if (ret == 1) {
    print_errno(APP_NAME ": failed to open the directory named [%s]", src);
  } else if (ret == 2) {
    print_errno(APP_NAME ": failed creating directory [%s]", target_fullpath);
  }

  return ret;
}
