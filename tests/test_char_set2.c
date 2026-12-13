/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "../src/utils/char_hash_set/char_hash_set.c"
#include "../src/utils/char_hash_set/char_hash_set.h"
#include "../src/utils/hash/hash.c"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void clean(CharSet **set)
{
  if (set == nullptr)
    return;

  char_set_free_all(*set);

  *set = nullptr;
}

int main(void)
{
  CharSet *set [[gnu::cleanup(clean)]] = char_set_new();

  assert(!char_set_count(set));

  char *aboba = malloc(sizeof("aboba"));
  sprintf(aboba, "aboba");
  char_set_add(set, aboba);

  assert(char_set_count(set) == 1);
  assert(!strcmp("aboba", char_set_get_next(set)));

  return 0;
}
