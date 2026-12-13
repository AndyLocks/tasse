/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "../src/utils/file_names/file_names.c"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
  char *result = file_concat("aboba", "aga");
  printf("%s\n", result);
  assert(!strcmp(result, "aboba/aga"));
  assert(!strcmp("aga", file_name(result)));

  free(result);

  assert(!strcmp("biba", file_name("digga/boba/biba")));
}
