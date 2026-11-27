#include "file_names.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *file_name(const char *path)
{
  size_t i;
  for (i = strlen(path) - 1; path[i] != '/'; i--) {
    if (i == 0)
      return (char *)path;
  }

  return (char *)path + i + 1;
}

char *file_concat(const char *left, const char *right)
{
  int len = strlen(left) + strlen(right) + 2;
  char *path = malloc(len);
  snprintf(path, len, "%s/%s", left, right);

  return path;
}
