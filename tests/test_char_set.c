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
  if (set == nullptr || *set == nullptr)
    return;

  char_set_free_all(*set);

  *set = nullptr;
}

static const char *array[] = { "aboba",
                               "digga",
                               "penis",
                               "c765773f-cd8b-4b0b-a4e2-7039bd0d8b3a",
                               "fcd96d84-c070-445a-98f5-fb5393dd2e1b",
                               "7a9eadb4-1777-4c7e-862d-b29399d753f1",
                               "edbfd1a8-9b0c-4bc8-8f6c-db6d03fc21f2",
                               "0126ff2e-2a68-4661-bd24-fabe5b198a00\n",
                               "00372237-1a27-418f-89cb-63866ba5814f",
                               "f0e07f3e-c633-41d7-9737-80456a85e688",
                               "be6e93c3-9e9b-4968-83b3-59b3b6409f7b",
                               "12a3a9b7-9d1c-49c5-b7b1-63d5c6fc5b8b\n\n" };

static bool contains(char *value)
{
  for (size_t i = 0; i < sizeof(array) / sizeof(char *); i++)
    if (!strcmp(value, array[i]))
      return true;

  return false;
}

int main(void)
{
  CharSet *set [[gnu::cleanup(clean)]] = char_set_new();

  assert(!char_set_count(set));

  for (size_t i = 0; i < sizeof(array) / sizeof(char *); i++) {
    size_t len = strlen(array[i]) + 1;
    char *aboba = malloc(sizeof(char) * len);
    strcpy(aboba, array[i]);

    assert(char_set_add(set, aboba) == 0);
    assert(char_set_add(set, aboba) == 3);
    assert(char_set_add(set, aboba) == 3);
    assert(char_set_add(set, aboba) == 3);

    assert(char_set_count(set) == i + 1);
  }

  for (size_t i = 0; i < sizeof(array) / sizeof(char *); i++) {
    assert(contains(char_set_get_next(set)));
  }

  assert(char_set_get_next(set) == nullptr);

  assert(char_set_count(set) == 12);

  return 0;
}
