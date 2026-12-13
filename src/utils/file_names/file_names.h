/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include <stdlib.h>

[[gnu::nonnull, gnu::access(read_only, 1)]]
extern char *file_name(const char *path);

[[gnu::nonnull, gnu::malloc(free), gnu::access(read_only, 1),
  gnu::access(read_only, 2)]]
extern char *file_concat(const char *left, const char *right);

// assert(has_extension("name/aboba.md", "md"));
[[gnu::nonnull, gnu::access(read_only, 1), gnu::access(read_only, 2)]]
extern bool ends_with(const char *name, const char *ext);

[[gnu::nonnull, gnu::access(read_write, 1)]]
extern char *remove_ext(char *name);
