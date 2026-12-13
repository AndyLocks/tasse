/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include <stddef.h>

typedef struct CharArray CharArray;

extern CharArray *char_array_new();
extern void char_array_add(CharArray *array, char c);
extern char *char_array_get(CharArray *array);
extern size_t char_array_len(CharArray *array);

extern void char_array_free_all(CharArray *array);
extern void char_array_free(CharArray *array);
