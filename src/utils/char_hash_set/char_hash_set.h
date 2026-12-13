/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <stddef.h>
typedef struct CharSet CharSet;

extern CharSet *char_set_new(void);
extern int char_set_add(CharSet *set, const char *value);
extern bool char_set_contains(const CharSet *set, char *string);

extern char *char_set_get_next(CharSet *set);

extern size_t char_set_count(CharSet *set);

extern void char_set_free(CharSet *set);
extern void char_set_free_content(CharSet *set);
extern void char_set_free_all(CharSet *set);
