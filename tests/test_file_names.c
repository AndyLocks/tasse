/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "../src/utils/file_names/file_names.c"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  assert(ends_with("aboba.md", "md"));
  assert(ends_with("aboba", "aboba"));
  assert(ends_with("aboba", "a"));

  assert(!ends_with("aboba.md", "pdf"));
  assert(!ends_with("a", "pdf"));

  assert(!ends_with("", "pdf"));
  assert(!ends_with("aboba", ""));
  assert(!ends_with("", ""));

  char *aboba = malloc(9);
  snprintf(aboba, 9, "%s", "aboba.md");

  assert(!strcmp(remove_ext(aboba), "aboba"));

  free(aboba);
}
