#include "core.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>

int copy_file(const char *src, const char *target)
{
  FILE *source = fopen(src, "rb");
  if (!source) {
    fprintf(stderr, "Cannot open the file [%s]: %s\n", src, strerror(errno));
    return 1;
  }

  FILE *destination = fopen(target, "wb");
  if (!destination) {
    fprintf(stderr, "Cannot open the file [%s]: %s\n", src, strerror(errno));
    fclose(source);
    return 1;
  }

  char buffer[64 * 1024];
  size_t bytes;

  int result = 0;

  while ((bytes = fread(buffer, 1, sizeof(buffer), source)) > 0) {
    if (fwrite(buffer, 1, bytes, destination) != bytes) {
      fprintf(stderr, "Error writing to [%s]: %s\n", target, strerror(errno));
      result = 1;
      break;
    }
  }

  if (ferror(source)) {
    fprintf(stderr, "Error reading [%s]: %s\n", src, strerror(errno));
    result = 1;
  }

  if (fclose(destination) != 0) {
    perror("Close destination");
    result = 1;
  }

  if (fclose(source) != 0) {
    perror("Close source");
    result = 1;
  }

  return result;
}
