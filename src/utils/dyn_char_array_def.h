#pragma once
#include <stddef.h>

struct CharArray {
  size_t len;
  size_t capacity;
  char *array;
};
