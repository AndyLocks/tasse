/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "hash.h"
#include <stddef.h>
#include <string.h>

size_t hash_string(const char *key)
{
  size_t hash = 2166136261u;

  for (size_t i = 0; i < strlen(key); i++) {
    hash ^= key[i];
    hash *= 16777619;
  }

  return hash;
}
