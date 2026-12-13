/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "char_hash_set.h"
#include "../hash/hash.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define GROW_CAPACITY(capacity) ((capacity) * 2)
#define SCAPACITY 8

struct CharSet {
  size_t count;
  size_t capacity;
  char **array;
  size_t next_to_check;
};

CharSet *char_set_new(void)
{
  CharSet *set = malloc(sizeof(CharSet));
  char **array = calloc(SCAPACITY, sizeof(char *));

  if (array == nullptr) {
    free(set);

    return nullptr;
  }

#ifdef ENABLE_FILLING_ARRAY_WITH_NULL

  for (size_t i = 0; i < SCAPACITY; i++)
    array[i] = nullptr;

#endif

  set->array = array;
  set->count = 0;
  set->capacity = SCAPACITY;
  set->next_to_check = 0;

  return set;
}

static int add(CharSet *set, const char *value)
{
  if (value == nullptr)
    return 0;

  size_t index = hash_string(value) & (set->capacity - 1);
  for (size_t i = index;; i++) {
    if (i >= set->capacity)
      i = 0;

    if (set->array[i] == nullptr) {
      set->array[i] = (char *)value;
      set->count++;
      return 0;
    } else if (!strcmp(set->array[i], value)) {
      return 3;
    }
  }
}

int char_set_add(CharSet *set, const char *value)
{
  if (set->next_to_check)
    return 2;

  if ((float)set->count / set->capacity >= 0.75) {
    size_t old_capacity = set->capacity;
    size_t new_capacity = GROW_CAPACITY(old_capacity);

    char **new = malloc(sizeof(char *) * new_capacity);

    if (new == nullptr)
      return 1;

    CharSet new_set = { .capacity = new_capacity, .count = 0, .array = new };

    for (size_t i = 0; i < old_capacity; i++)
      if (set->array[i] != nullptr)
        add(&new_set, set->array[i]);

    free(set->array);

    set->array = new;
    set->capacity = new_capacity;
    set->count = new_set.count;
    set->next_to_check = 0;
  }

  return add(set, value);
}

bool char_set_contains(const CharSet *set, char *string)
{
  size_t index = hash_string(string) & (set->capacity - 1);

  for (size_t i = index; i < set->capacity; i++) {
    if (!strcmp(set->array[i], string))
      return true;
  }

  return false;
}

char *char_set_get_next(CharSet *set)
{
  for (size_t i; (i = set->next_to_check++) < set->capacity;) {
    if (set->array[i] != nullptr) {
      return set->array[i];
    }
  }

  set->next_to_check = 0;

  return nullptr;
}

void char_set_free(CharSet *set)
{
  if (set == nullptr)
    return;

  free(set->array);
  free(set);
}

void char_set_free_content(CharSet *set)
{
  if (set == nullptr)
    return;

  for (size_t i = 0; i < set->capacity; i++) {
    free(set->array[i]);
  }
}

void char_set_free_all(CharSet *set)
{
  if (set == nullptr)
    return;

  char_set_free_content(set);
  char_set_free(set);
}

size_t char_set_count(CharSet *set)
{
  size_t result = 0;

  for (size_t i = 0; i < set->capacity; i++) {
    if (set->array[i] != nullptr)
      result++;
  }

  return result;
}
