#pragma once
#include "../ignore/ignore_all.h"

[[gnu::nonnull]]
extern void core_set_space(IgnoreSpace *space);
[[gnu::nonnull]]
extern int copy_file(const char *src, const char *target);
[[gnu::nonnull]]
extern int cp(const char *src_path, const char *target_path);
[[gnu::nonnull]]
extern int copy_link(const char *src, const char *target);
