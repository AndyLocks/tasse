/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "core/core.h"
#include "core/vars.h"
#include "error/io_err.h"
#include "ignore/ignore.h"
#include "ignore/ignore_global_space.h"
#include "ignore/utils/ignore_io.h"
#include "utils/char_hash_set/char_hash_set.h"
#include "utils/colors.h"
#include "utils/dyn_char_array/dyn_char_array.h"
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
#include <string.h>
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

static void handler(char *file)
{
  fprintf(stderr, APP_NAME ": skipping %s\n", file);
}

static void clean_char_set(CharSet **set)
{
  if (set == nullptr || *set == nullptr)
    return;

  char_set_free_all(*set);

  *set = nullptr;
}

static void clean_char_array(CharArray **array)
{
  if (array == nullptr || *array == nullptr)
    return;

  char_array_free_all(*array);

  *array = nullptr;
}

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
    src = jaradd(file_concat(jaradd(file_concat(getenv("HOME"), ".tasse")), argv[2]));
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
    CharSet *set [[gnu::cleanup(clean_char_set)]] = char_set_new();

    vars_get_all(src, set, handler);

    static char path[] = "/tmp/tasse-XXXXXX";

    int fd = mkstemp(path);

    if (fd < 0) {
      perror(APP_NAME ": error creating tmp file");

      return 1;
    }

    char *next;
    while ((next = char_set_get_next(set)) != nullptr) {
      write(fd, next, strlen(next));

      char *next_env_value = getenv(next);

      if (next_env_value) {
        write(fd, "=", 1);
        write(fd, next_env_value, strlen(next_env_value));
        write(fd, "\n", 1);
      } else
        write(fd, "=\n", 2);
    }

    close(fd);

    char *editor = getenv("EDITOR");

    if (!editor || !*editor)
      editor = "vi";

    pid_t pid = fork();

    if (!pid) {
      execlp(editor, editor, path, nullptr);
      print_errno("Error executing %s", editor);
      exit(127);
    }

    if (pid < 0) {
      print_errno("Cannot create fork for %s", editor);
      unlink(path);
      return 1;
    }

    int status;
    if (waitpid(pid, &status, 0) == -1) {
      perror("Error awaiting editor fork");
      unlink(path);
      return 1;
    }

    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
      FILE *file [[gnu::cleanup(close_file)]] = fopen(path, "r");

      if (!file) {
        print_errno("Cannot open file named %s", path);

        return 1;
      }

      CharArray *env [[gnu::cleanup(clean_char_array)]] = char_array_new();
      CharArray *value [[gnu::cleanup(clean_char_array)]] = char_array_new();

      int c;
      bool env_ready = false;
      while ((c = fgetc(file)) != EOF) {
        if (c == '=') {
          env_ready = true;
          continue;
        }

        else if (c == '\n') {
          if (env_ready) {
            setenv(char_array_get(env), char_array_get(value), 1);

            char_array_free_all(env);
            char_array_free_all(value);

            env = char_array_new();
            value = char_array_new();
          } else {
            char_array_free_all(env);

            env = char_array_new();
          }

          env_ready = false;

          continue;
        }

        char_array_add(env_ready ? value : env, c);
      }
    }

    unlink(path);
  }

  int ret = cp(src, target_fullpath);

  if (ret == 1) {
    print_errno(APP_NAME ": failed to open the directory named [%s]", src);
  } else if (ret == 2) {
    print_errno(APP_NAME ": failed creating directory [%s]", target_fullpath);
  }

  return ret;
}
