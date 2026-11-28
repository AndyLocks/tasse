#pragma once
#include <stdlib.h>

[[gnu::nonnull, gnu::access(read_only, 1)]]
extern char *file_name(const char *path);

[[gnu::nonnull, gnu::malloc(free, 1), gnu::access(read_only, 1),
  gnu::access(read_only, 2)]]
extern char *file_concat(const char *left, const char *right);
