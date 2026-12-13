/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "ignore_io.h"
#include "../ignore_all.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

IgnoreSpace *ignore_from_file(const char *path, void (*handler)(int))
{
  FILE *file = fopen(path, "r");

  if (file == nullptr) {
    if (errno == ENOENT)
      return nullptr;

    handler(errno);
    errno = 0;

    return nullptr;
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
    return nullptr;
  }

  if (fclose(file)) {
    free(ignore_list);
    handler(errno);
    errno = 0;

    return nullptr;
  }

  ignore_list[read] = '\0';

  IgnoreSpace *space = malloc(sizeof(IgnoreSpace));
  space->ignore_list = ignore_list;

  return space;
}
