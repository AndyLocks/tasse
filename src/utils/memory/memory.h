/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include "../../ignore/ignore_all.h"
#include <stdio.h>

extern void clean_ignore_space(IgnoreSpace **space);
[[gnu::nonnull]]
extern void clean_char(char **ptr);
extern void close_file(FILE **file);
extern void clean_ptr(void **ptr);
