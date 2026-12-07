#include "ignore_global_space.h"
#include "ignore.h"

static const IgnoreSpace *_space = nullptr;

void ignore_global_set(const IgnoreSpace *space)
{
  _space = space;
}

extern IgnoreSpace *ignore_global_get()
{
  return (IgnoreSpace *)_space;
}
