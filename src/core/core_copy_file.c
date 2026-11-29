#include "../utils/file_names.h"
#include "core.h"
#include <errno.h>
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

#define PREDICATE                                                              \
  ((place >= 'A' && place <= 'Z') || (place >= 'a' && place <= 'z') ||         \
   place == '_' || place == '-')

static int copy_template(FILE *src, FILE *target)
{
  int c;
  while ((c = fgetc(src)) != EOF) {
    if (c == '{') {
      int next = fgetc(src);
      if (next == EOF) {
        fputc(c, target);

        return 0;
      }
      if (next != '{') {
        fputc(c, target);
        fputc(next, target);

        continue;
      }
      next = fgetc(src);
      if (next == EOF) {
        fputc('{', target);
        fputc('{', target);

        return 0;
      }
      if (next == '{') {
        do {
          fputc('{', target);
          next = fgetc(src);
          if (next == EOF) {
            return 0;
          }
        } while (next == '{');
        continue;
      }
      // TODO: write dyn array for this shit

    }

    fputc(c, target);
  }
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
