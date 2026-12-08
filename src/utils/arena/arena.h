#pragma once

#include <stddef.h>

typedef struct Arena Arena;

extern Arena *arena_new();
extern void *arena_alloc(Arena *arena, size_t size);
extern void *arena_add(Arena *arena, void *ptr);
extern void arena_free(Arena *arena);
