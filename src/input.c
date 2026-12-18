#include "core/vars.h"
#include "utils/char_hash_set/char_hash_set.h"
#include "utils/dyn_char_array/dyn_char_array.h"
#include "utils/io/io.h"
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

int _input(char *src)
{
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

  return 0;
}
