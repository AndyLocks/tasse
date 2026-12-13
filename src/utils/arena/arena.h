/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <stddef.h>

typedef struct Arena Arena;

extern Arena *arena_new();
extern void *arena_alloc(Arena *arena, size_t size);
extern void *arena_add(Arena *arena, void *ptr);
extern void arena_free(Arena *arena);
