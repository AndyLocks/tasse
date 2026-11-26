#pragma once
#include "../ignore.h"

[[gnu::nonnull]]
extern IgnoreSpace *ignore_from_file(char *path, void (*handler)(int));
