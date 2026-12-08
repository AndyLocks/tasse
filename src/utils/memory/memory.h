#pragma once
#include "../../ignore/ignore_all.h"
#include <stdio.h>

[[gnu::nonnull]]
extern void clean_ignore_space(IgnoreSpace **space);
[[gnu::nonnull]]
extern void clean_char(char **ptr);
extern void close_file(FILE **file);
