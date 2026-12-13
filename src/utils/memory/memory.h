#pragma once
#include "../../ignore/ignore_all.h"
#include "../arena/arena.h"
#include <stdio.h>

extern void clean_ignore_space(IgnoreSpace **space);
[[gnu::nonnull]]
extern void clean_char(char **ptr);
extern void close_file(FILE **file);
extern void clean_arena(Arena **arena);
extern void clean_ptr(void **ptr);
