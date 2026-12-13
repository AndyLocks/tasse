/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

// More complex mechanism for handling IO errors, in cases where the function
// opening a file must free the file, potentially causing a new error and
// rewriting the previously set errno variable

#define RESET 0

extern void ioerr_set(int errno);
extern int ioerr_get();

// If there was an error, print it and exit, otherwise return
extern void print_and_exit();

// If there was an error, print it and exit, otherwise return
// If errno is not 0, print it as well
extern void print_all_and_exit();
