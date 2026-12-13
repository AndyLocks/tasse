/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "../utils/char_hash_set/char_hash_set.h"

extern int vars_get(const char *file, CharSet *set);
extern int vars_get_all(const char *dir, CharSet *set,
                        void (*error_handler)(char *file_name));
