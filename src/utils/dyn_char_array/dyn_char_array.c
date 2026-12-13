/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "dyn_char_array.h"
#include "dyn_char_array_all.h"
#include <stddef.h>
#include <stdlib.h>

#define GROW_CAPACITY(capacity) ((capacity) * 2)
#define DEFAULT_CAPACITY 8

CharArray *char_array_new()
{
  CharArray *ca = malloc(sizeof(CharArray));

  if (ca == nullptr)
    return nullptr;

  char *array = malloc(DEFAULT_CAPACITY * sizeof(char));

  if (array == nullptr)
    return nullptr;

  ca->array = array;
  ca->capacity = DEFAULT_CAPACITY;
  ca->len = 0;

  return ca;
}

void char_array_add(CharArray *array, char c)
{
  if (array->len >= array->capacity - 1) {
    size_t new_cap = GROW_CAPACITY(array->capacity);
    char *new = realloc(array->array, new_cap);

    array->array = new;
    array->capacity = new_cap;
  }

  array->array[array->len++] = c;
  array->array[array->len] = '\0';
}

char *char_array_get(CharArray *array)
{
  if (array == nullptr)
    return nullptr;

  return array->array;
}

size_t char_array_len(CharArray *array)
{
  return array->len;
}

void char_array_free_all(CharArray *array)
{
  if (array == nullptr)
    return;

  free(array->array);
  free(array);
}

void char_array_free(CharArray *array)
{
  if (array == nullptr)
    return;

  free(array);
}
