#include "../ignore/ignore_global_space.h"
#include "../utils/char_hash_set/char_hash_set.h"
#include "../utils/dyn_char_array/dyn_char_array.h"
#include "../utils/file_names/file_names.h"
#include "../utils/io/io.h"
#include "../utils/memory/memory.h"
#include "core.h"
#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct dirent ENT;

static void clean_char_array(CharArray **array)
{
  if (array == nullptr || *array == nullptr)
    return;

  char_array_free_all(*array);

  *array = nullptr;
}

static void clean_dir(DIR **dir)
{
  if (dir == nullptr || *dir == nullptr)
    return;

  closedir(*dir);

  *dir = nullptr;
}

static void clean_char_set(CharSet **set)
{
  if (set == nullptr || *set == nullptr)
    return;

  char_set_free_all(*set);

  *set = nullptr;
}

#define GET_CHAR()                                                             \
  __extension__({                                                              \
    c = fgetc(ffile);                                                          \
    if (c == EOF)                                                              \
      break;                                                                   \
  })

#define PREDICATE(x)                                                           \
  ((x >= 'A' && x <= 'Z') || (x >= 'a' && x <= 'z') || x == '_' || x == '-')

static int print_vars(const char *file, CharSet *set)
{
  FILE *ffile [[gnu::cleanup(close_file)]] = fopen(file, "r");

  if (!ffile)
    return 1;

  int c;
  while ((c = fgetc(ffile)) != EOF) {
    if (c == '{') {
      GET_CHAR();
      if (c != '[')
        continue;

      CharArray *array [[gnu::cleanup(clean_char_array)]] = char_array_new();

      for (;;) {
        GET_CHAR();

        if (PREDICATE(c))
          char_array_add(array, c);
        else if (c == ']') {
          GET_CHAR();
          if (c == '}') {
            size_t size = char_array_len(array) * sizeof(char) + 1;
            char *new = malloc(size);

            if (!new)
              return 1;

            memcpy(new, char_array_get(array), size);

            if (char_set_add(set, new) == 3)
              free(new);
          }
          break;
        }
      }
    }
  }

  return 0;
}

static int _list_vars(const char *src, CharSet *set)
{
  DIR *dir [[gnu::cleanup(clean_dir)]] = opendir(src);
  if (!dir) {
    print_errno(APP_NAME ": failed to open the directory named [%s]", src);

    return 1;
  }

  IgnoreSpace *space = ignore_global_get();

  ENT *entry;
  while ((entry = readdir(dir)) != nullptr) {
    if (!(space == nullptr || !ignore(space, entry->d_name)) ||
        !strcmp(entry->d_name, ".") || !strcmp(entry->d_name, "..") ||
        !strcmp(entry->d_name, ".tasseignore"))
      continue;

    char *src_fullpath [[gnu::cleanup(clean_char)]] =
            file_concat(src, entry->d_name);

    if (entry->d_type == DT_DIR) {
      if (_list_vars(src_fullpath, set))
        fprintf(stderr, APP_NAME ": skipping %s\n", src_fullpath);
    } else {
      if (ends_with(entry->d_name, ".tasse") && print_vars(src_fullpath, set))
        fprintf(stderr, APP_NAME ": skipping %s\n", src_fullpath);
    }
  }

  return 0;
}

int list_vars(const char *src)
{
  CharSet *result [[gnu::cleanup(clean_char_set)]] = char_set_new();

  int r;
  if ((r = _list_vars(src, result)))
    return r;

  char *next = char_set_get_next(result);

  if (!next)
    return 0;

  printf("%s", next);

  while ((next = char_set_get_next(result)))
    printf(" %s", next);

  printf("\n");

  return 0;
}
