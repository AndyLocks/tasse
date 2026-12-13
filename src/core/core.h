/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include "../ignore/ignore_all.h"

[[gnu::nonnull, gnu::access(read_only, 1), gnu::access(read_write, 2)]]
extern int copy_file(const char *src, char *target);
[[gnu::nonnull, gnu::access(read_only, 1), gnu::access(read_only, 2)]]
extern int cp(const char *src_path, const char *target_path);
[[gnu::nonnull, gnu::access(read_only, 1), gnu::access(read_only, 2)]]
extern int copy_link(const char *src, const char *target);
extern int list_vars(const char *src);
