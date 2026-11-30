#include "../utils/dyn_char_array_all.h"
#include "../utils/file_names.h"
#include "core.h"
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void close_file(FILE **file)
{
  if (*file == nullptr)
    return;

  fclose(*file);
  *file = nullptr;
}

static void clear_char_array(CharArray **array)
{
  if (array == nullptr || *array == nullptr)
    return;

  char_array_free(*array);
}

static int normal_copy(FILE *src, FILE *target)
{
  char buffer[64 * 1024];
  size_t bytes;

  while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0) {
    if (fwrite(buffer, 1, bytes, target) != bytes) {
      return 1;
    }
  }

  return 0;
}

#define PREDICATE(x)                                                           \
  ((x >= 'A' && x <= 'Z') || (x >= 'a' && x <= 'z') || x == '_' || x == '-')

#define RELEASE                                                                \
  __extension__({                                                              \
    size_t count = char_array_len(array);                                      \
                                                                               \
    if (fwrite(char_array_get(array), sizeof(char), count, target) != count) { \
      return 1;                                                                \
    }                                                                          \
  })

static int copy_template(FILE *src, FILE *target)
{
  int c;
  while ((c = fgetc(src)) != EOF) {
    if (c == '{') {
      CharArray *array [[gnu::cleanup(clear_char_array)]] = char_array_new();

      if (array == nullptr) {
        fprintf(stderr, APP_NAME ": sorry, I cannot allocate a buffer :D\n");
        return 1;
      }

      char_array_add(array, c);

      c = fgetc(src);
      if (c == EOF) {
        fputc('{', target);
        return 0;
      }

      char_array_add(array, c);

      if (c != '[') {
        RELEASE;

        continue;
      }

      bool close = false;
      for (;;) {
        c = fgetc(src);
        if (c == EOF) {
          RELEASE;
        }

        char_array_add(array, c);

        if (c == ']') {
          if (close) {
            RELEASE;
            break;
          }
          close = true;
          continue;
        }

        if (!close && !PREDICATE(c)) {
          RELEASE;

          break;
        }

        if (close) {
          if (c == '}') {
            char *result = char_array_get(array);
            result[array->len - 2] = '\0';
            result += 2;

            char *value = getenv(result);
            if (value == nullptr)
              break;

            size_t count = strlen(value);
            if (fwrite(value, sizeof(char), count, target) != count) {
              return 1;
            }

            break;
          } else {
            RELEASE;

            break;
          }
        }
      }
    } else {
      fputc(c, target);
    }
  }

  return 0;
}

int copy_file(const char *src, char *target)
{
  FILE *source [[gnu::cleanup(close_file)]] = fopen(src, "rb");
  if (!source) {
    fprintf(stderr, APP_NAME ": cannot open the file [%s]: %s\n", src,
            strerror(errno));
    return 1;
  }

  bool template = ends_with(target, ".tasse");
  if (template) {
    target = remove_ext(target);
  }

  FILE *destination [[gnu::cleanup(close_file)]] = fopen(target, "wb");
  if (!destination) {
    fprintf(stderr, APP_NAME ": cannot open the file [%s]: %s\n", src,
            strerror(errno));
    return 1;
  }

  if (template) {
    if (copy_template(source, destination)) {
      fprintf(stderr, APP_NAME ": error writing to [%s]: %s\n", target,
              strerror(errno));

      return 1;
    }
  } else if (normal_copy(source, destination)) {
    fprintf(stderr, APP_NAME ": error writing to [%s]: %s\n", target,
            strerror(errno));

    return 1;
  }

  if (ferror(source)) {
    fprintf(stderr, APP_NAME ": error reading [%s]: %s\n", src,
            strerror(errno));

    return 1;
  }

  return 0;
}
