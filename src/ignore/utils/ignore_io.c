#include "ignore_io.h"
#include "../ignore_all.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

IgnoreSpace *ignore_from_file(const char *path, void (*handler)(int))
{
  FILE *file = fopen(path, "r");

  if (file == NULL) {
    if (errno == ENOENT)
      return NULL;

    handler(errno);
    errno = 0;

    return NULL;
  }

  fseek(file, 0, SEEK_END);
  int size = ftell(file);
  rewind(file);

  char *ignore_list = malloc((size_t)size + 1);

  size_t read = fread(ignore_list, 1, (size_t)size, file);

  if (ferror(file)) {
    free(ignore_list);
    handler(errno);
    errno = 0;
    fclose(file);
    return NULL;
  }

  if (fclose(file)) {
    handler(errno);
    errno = 0;

    return NULL;
  }

  ignore_list[read] = '\0';

  IgnoreSpace *space = malloc(sizeof(IgnoreSpace));
  space->ignore_list = ignore_list;

  return space;
}
