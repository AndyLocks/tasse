#include "memory.h"
#include <stdlib.h>

void clean_ignore_space(IgnoreSpace **space)
{
  if (*space == nullptr)
    return;

  ignore_free(*space);
  *space = nullptr;
}

void clean_char(char **ptr)
{
  free(*ptr);
  *ptr = nullptr;
}
