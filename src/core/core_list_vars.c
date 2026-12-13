/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "../utils/char_hash_set/char_hash_set.h"
#include "core.h"
#include "vars.h"
#include <dirent.h>
#include <stddef.h>
#include <stdio.h>

typedef struct dirent ENT;

static void clean_char_set(CharSet **set)
{
  if (set == nullptr || *set == nullptr)
    return;

  char_set_free_all(*set);

  *set = nullptr;
}

static void handler(char *file)
{
  fprintf(stderr, APP_NAME ": skipping %s\n", file);
}

int list_vars(const char *src)
{
  CharSet *result [[gnu::cleanup(clean_char_set)]] = char_set_new();

  int r;
  if ((r = vars_get_all(src, result, handler)))
    return r;

  char *next = char_set_get_next(result);

  if (!next)
    return 0;

  printf("%s", next);

  while ((next = char_set_get_next(result)))
    printf(" %s", next);

  printf("\n");

  return 0;
}
