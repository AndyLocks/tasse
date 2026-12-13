/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

[[noreturn, gnu::nonnull(1), gnu::access(read_only, 1)]]
extern void print_errno_and_exit(const char *format, ...);

[[gnu::nonnull(1), gnu::access(read_only, 1)]]
extern void if_errno_print_and_exit(const char *format, ...);

[[gnu::nonnull(1), gnu::access(read_only, 1)]]
extern void print_errno(const char *format, ...);

[[gnu::nonnull(1), gnu::access(read_only, 1)]]
extern void print_errno_and_reset(const char *format, ...);
