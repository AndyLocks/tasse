#include "core.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>

static void close_file(FILE **file)
{
  if (*file == nullptr)
    return;

  fclose(*file);
  *file = nullptr;
}

int copy_file(const char *src, const char *target)
{
  FILE *source [[gnu::cleanup(close_file)]] = fopen(src, "rb");
  if (!source) {
    fprintf(stderr, APP_NAME ": cannot open the file [%s]: %s\n", src, strerror(errno));
    return 1;
  }

  FILE *destination [[gnu::cleanup(close_file)]] = fopen(target, "wb");
  if (!destination) {
    fprintf(stderr, APP_NAME ": cannot open the file [%s]: %s\n", src, strerror(errno));
    return 1;
  }

  char buffer[64 * 1024];
  size_t bytes;

  int result = 0;

  while ((bytes = fread(buffer, 1, sizeof(buffer), source)) > 0) {
    if (fwrite(buffer, 1, bytes, destination) != bytes) {
      fprintf(stderr, APP_NAME ": error writing to [%s]: %s\n", target, strerror(errno));
      result = 1;
      break;
    }
  }

  if (ferror(source)) {
    fprintf(stderr, APP_NAME ": error reading [%s]: %s\n", src, strerror(errno));
    result = 1;
  }

  return result;
}
