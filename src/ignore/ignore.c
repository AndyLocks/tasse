/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "ignore_all.h"
#include <stdlib.h>

bool ignore(IgnoreSpace *space, const char *name)
{
  if (*name == '\0')
    return false;

  char *list = space->ignore_list;

  for (; *list == '\n'; list += 1)
    ;

  for (size_t i = 0;;) {
    if (name[i] == '\n')
      return false;

    if (list[i] == name[i]) {
      if (name[i] == '\0')
        return true;

      i++;
      continue;
    } else {
      if (name[i] == '\0' && list[i] == '\n')
        return true;
    }

    // Skip part. If the strings are equal, this code is unreachable
    while (list[i] != '\n') {
      if (list[i++] == '\0')
        return false;
    }

    for (; list[i] == '\n'; i++)
      ;

    list += i;
    i = 0;
  }
}

void ignore_free(IgnoreSpace *space)
{
  if (space == nullptr)
    return;

  free(space->ignore_list);
  free(space);
}
