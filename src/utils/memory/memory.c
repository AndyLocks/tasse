/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "memory.h"
#include <stdlib.h>

void clean_ignore_space(IgnoreSpace **space)
{
  if (*space == nullptr)
    return;

  ignore_free(*space);
  *space = nullptr;
}

void clean_char(char **ptr)
{
  free(*ptr);
  *ptr = nullptr;
}

void close_file(FILE **file)
{
  if (*file == nullptr)
    return;

  fclose(*file);
  *file = nullptr;
}

void clean_arena(Arena **arena)
{
  if (arena == nullptr || *arena == nullptr)
    return;

  arena_free(*arena);

  *arena = nullptr;
}

void clean_ptr(void **ptr)
{
  if (ptr == nullptr || *ptr == nullptr)
    return;

  free(*ptr);

  *ptr = nullptr;
}
