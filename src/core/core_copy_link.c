/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "../utils/memory/memory.h"
#include "core.h"
#include <stddef.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

int copy_link(const char *src, const char *target)
{
  struct stat st;

  if (lstat(src, &st)) {
    return 2;
  }

  size_t size = st.st_size + 1;
  char *buf [[gnu::cleanup(clean_char)]] = malloc(size);

  if (buf == nullptr)
    return 1;

  if (readlink(src, buf, size) == -1)
    return 3;

  buf[size - 1] = '\0';

  if (symlink(buf, target))
    return 4;

  return 0;
}
