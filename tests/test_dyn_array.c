/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "../src/utils/dyn_char_array/dyn_char_array.c"
#include "../src/utils/dyn_char_array/dyn_char_array_all.h"
#include <assert.h>
#include <string.h>

static void clean(CharArray **array)
{
  if (array == nullptr || *array == nullptr)
    return;

  char_array_free_all(*array);
  *array = nullptr;
}

int main(void)
{
  char *aboba = "abobaagadigga9db05920-d000-4e60-bb44-fa9b398b831d";
  CharArray *array [[gnu::cleanup(clean)]] = char_array_new();

  for (int i = 0; aboba[i] != '\0'; i++) {
    char_array_add(array, aboba[i]);
    assert(!strncmp(aboba, char_array_get(array), i + 1));
  }
}
