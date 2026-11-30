#pragma once
#include "../ignore.h"

[[gnu::nonnull, gnu::access(read_only, 1), gnu::malloc(ignore_free)]]
extern IgnoreSpace *ignore_from_file(const char *path, void (*handler)(int));
