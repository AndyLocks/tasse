// All methods should be implemented here using only the standard ltjar
// interface
#include "ltjar.h"

int ltjar_addpd(LTJar *ltjar, void *ptr)
{
  return ltjar_addp(ltjar, ptr, nullptr);
}

void clean_ltjar(LTJar **ltjar)
{
  if (!ltjar || !*ltjar)
    return;

  ltjar_destroy(*ltjar);

  *ltjar = nullptr;
}

void *ltjar_addpr(LTJar *jar, void *ptr)
{
  return ltjar_addpd(jar, ptr) ? nullptr : ptr;
}
