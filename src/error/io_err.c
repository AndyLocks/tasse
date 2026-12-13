/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "io_err.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int error = 0;

void ioerr_set(int _errno)
{
  error = _errno;
  errno = 0;
}

int ioerr_get()
{
  return error;
}

void print_and_exit()
{
  if (error == 0)
    return;

  fprintf(stderr, APP_NAME ": IO Error: %s\n", strerror(error));
  exit(error);
}

void print_all_and_exit()
{
  if (error == 0 && errno == 0)
    return;

  if (error) {
    fprintf(stderr, APP_NAME ": IO Error: %s\n", strerror(error));
  }

  if (errno) {
    fprintf(stderr, APP_NAME ": IO Error: %s\n", strerror(errno));
  }

  exit(error);
}
