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

  for (int i = 0;;) {
    // Compare each letter; if it is \0 -> jump to the conclussion
    if (name[i] != '\0' && list[i] != name[i]) {
      // Jump to the next name in the list
      while (list[i] != '\n') {
        if (list[i++] == '\0') {
          return false;
        }
      }

      for (; list[i] == '\n'; i++)
        ;

      list = list + i;
      i = 0;

      continue;
    }

    if (name[i] == '\n' && list[i] == '\n')
      return false;

    if (list[i] == '\n' || list[i] == '\0')
      return true;

    i++;
  }
}

void ignore_free(IgnoreSpace *space)
{
  if (space == nullptr)
    return;

  free(space->ignore_list);
  free(space);
}
