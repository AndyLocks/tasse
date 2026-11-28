#pragma once
#include "../ignore/ignore_all.h"

[[gnu::nonnull, gnu::access(read_only, 1)]]
extern void core_set_space(IgnoreSpace *space);
[[gnu::nonnull, gnu::access(read_only, 1), gnu::access(read_only, 2)]]
extern int copy_file(const char *src, const char *target);
[[gnu::nonnull, gnu::access(read_only, 1), gnu::access(read_only, 2)]]
extern int cp(const char *src_path, const char *target_path);
[[gnu::nonnull, gnu::access(read_only, 1), gnu::access(read_only, 2)]]
extern int copy_link(const char *src, const char *target);
