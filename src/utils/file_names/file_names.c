/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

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

bool ends_with(const char *name, const char *ext)
{
  if (*name == '\0' || *ext == '\0')
    return false;

  for (int i = strlen(name) - 1, j = strlen(ext) - 1; name[i] == ext[j];
       i--, j--) {
    if (i == 0 || j == 0) {
      return true;
    }
  }

  return false;
}

char *remove_ext(char *name)
{
  if (*name == '\0')
    return name;

  for (int i = strlen(name) - 1; i > 0; i--) {
    if (name[i] == '.') {
      name[i] = '\0';
      return name;
    }
  }

  return nullptr;
}
