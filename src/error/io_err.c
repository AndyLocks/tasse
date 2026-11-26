#include "io_err.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int error = 0;

void ioerr_set(int errno)
{
  error = errno;
}

int ioerr_get()
{
  return error;
}

void print_and_exit()
{
  if (error == 0) return;

  fprintf(stderr, "IO Error: %s\n", strerror(error));
  exit(error);
}
