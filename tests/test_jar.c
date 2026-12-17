#include "../src/utils/ltjar/ltjar.c"
#include "../src/utils/ltjar/ltjar.h"
#include "../src/utils/ltjar/ltjar_lib.c"
#include <assert.h>
#include <stdlib.h>

#define jarloc(size) ltjar_alloc(jar, size)

int free_count = 0;

void free_custom(void *ptr)
{
  free_count++;
  free(ptr);
}

int main(void)
{
  do {
    LTJar *jar [[gnu::cleanup(clean_ltjar)]] = ltjar_new();

    char *ptr1 = jarloc(sizeof("aboba"));
    int *ptr2 = jarloc(sizeof(int));
    void *ptr3 = jarloc(64);

    char *ptr4 = malloc(sizeof("aga"));
    ltjar_addpd(jar, ptr4);

    for (int i = 0; i < 10; i++) {
      ltjar_addp(jar, malloc(16), free_custom);
      ltjar_addp(jar, malloc(32), free_custom);
      ltjar_addp(jar, malloc(8), free_custom);
    }
  } while (false);

  assert(free_count == 3 * 10);

  return 0;
}
