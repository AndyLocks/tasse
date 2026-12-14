/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "../src/error/io_err.c"
#include "../src/ignore/ignore.c"
#include "../src/ignore/utils/ignore_io.c"
#include <assert.h>
#include <stdlib.h>

static IgnoreSpace *space;

static void aboba()
{
  assert(!ignore(space, "gaw"));
  assert(!ignore(space, "hi"));
  assert(!ignore(space, ""));
  assert(!ignore(space, "abob"));
  assert(!ignore(space, "aboba\n"));
  assert(!ignore(space, "\naboba"));
  assert(!ignore(space, "aboba\n\n"));
  assert(!ignore(space, "\ntest"));
  assert(!ignore(space, "\ntest\n"));
  assert(!ignore(space, "\n\nda"));
  assert(!ignore(space, "\n\nda\n"));
  assert(!ignore(space, "\nda\n"));
  assert(!ignore(space, "boba\n"));
  assert(!ignore(space, "\n"));
  assert(!ignore(space, "\ntest"));
  assert(!ignore(space, "\ndigga"));
  assert(!ignore(space, "a"));
  assert(!ignore(space, "aboba\n\n\n\nda\ntest\ndigga"));
  assert(!ignore(space, "\n\n\n\0\n"));
  assert(!ignore(space, "\0\0\n\n\n\0\n"));
}

int main(void)
{
  space = ignore_from_file("test_ignore/1", ioerr_set);
  aboba();
  ignore_free(space);

  space = ignore_from_file("test_ignore/2", ioerr_set);
  assert(ignore(space, "aboba"));
  assert(ignore(space, "test"));
  assert(ignore(space, "digga"));
  assert(ignore(space, "da"));
  aboba();
  ignore_free(space);

  space = ignore_from_file("test_ignore/3", ioerr_set);
  aboba();
  ignore_free(space);

  space = ignore_from_file("test_ignore/4", ioerr_set);
  aboba();
  ignore_free(space);

  space = ignore_from_file("test_ignore/5", ioerr_set);
  assert(ignore(space, "README.md"));
  aboba();
  ignore_free(space);

  space = ignore_from_file("test_ignore/6", ioerr_set);
  assert(!ignore(space, "aboba"));
  assert(!ignore(space, "a"));
  assert(!ignore(space, "abobaaboba\n"));
  ignore_free(space);

  space = ignore_from_file("test_ignore/7", ioerr_set);
  assert(!ignore(space, "aboba"));
  assert(ignore(space, "a"));
  assert(!ignore(space, "abobaaboba\n"));
  ignore_free(space);

  space = ignore_from_file("test_ignore/8", ioerr_set);
  assert(!ignore(space, "3"));
  ignore_free(space);

  return 0;
}
