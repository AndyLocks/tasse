/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "io.h"
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PRINT_ERRNO                                                            \
  __extension__({                                                              \
    va_list args;                                                              \
                                                                               \
    va_start(args, format);                                                    \
    vfprintf(stderr, format, args);                                            \
    va_end(args);                                                              \
                                                                               \
    fprintf(stderr, ": %s\n", strerror(errno));                                \
  })

void print_errno_and_exit(const char *format, ...)
{
  PRINT_ERRNO;

  exit(errno);
}

void if_errno_print_and_exit(const char *format, ...)
{
  if (errno == 0)
    return;

  PRINT_ERRNO;

  exit(errno);
}

void print_errno(const char *format, ...)
{
  if (errno == 0)
    return;

  PRINT_ERRNO;
}

void print_errno_and_reset(const char *format, ...)
{
  if (errno == 0)
    return;

  PRINT_ERRNO;

  errno = 0;
}

#undef PRINT_ERRNO
