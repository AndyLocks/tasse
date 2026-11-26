#pragma once
#include <stdlib.h>

[[gnu::nonnull]]
extern char *file_name(const char *path);

[[gnu::nonnull]] [[gnu::malloc(free, 1)]]
extern char *file_concat(const char *left, const char *right);
