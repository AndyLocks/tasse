/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "arena.h"
#include <stddef.h>
#include <stdlib.h>

#define SCAPACITY 8
#define GROW_CAPACITY(x) (x * 2)

struct Arena {
  size_t capacity;
  size_t count;
  void **arena;
};

Arena *arena_new()
{
  Arena *arena = malloc(sizeof(Arena));

  if (!arena)
    return nullptr;

  void **array = malloc(SCAPACITY * sizeof(void *));

  if (!array) {
    free(arena);
    return nullptr;
  }

  arena->arena = array;
  arena->capacity = SCAPACITY;
  arena->count = 0;

  return arena;
}

static void _arena_add(Arena *arena, void *ptr)
{
  if (arena->count >= arena->capacity) {
    size_t new_size = GROW_CAPACITY(arena->capacity);
    void **new = realloc(arena->arena, new_size);

    if (!new)
      return;

    arena->arena = new;
    arena->capacity = new_size;
  }

  arena->arena[arena->count++] = ptr;
}

void *arena_alloc(Arena *arena, size_t size)
{
  void *ptr = malloc(size);

  if (ptr == nullptr)
    return nullptr;

  _arena_add(arena, ptr);

  return ptr;
}

void *arena_add(Arena *arena, void *ptr)
{
  if (ptr == nullptr)
    return nullptr;

  _arena_add(arena, ptr);

  return ptr;
}

extern void arena_free(Arena *arena)
{
  for (size_t i = 0; i < arena->count; i++)
    free(arena->arena[i]);

  free(arena->arena);
  free(arena);
}
