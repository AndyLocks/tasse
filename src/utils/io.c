#include "io.h"
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_errno_and_exit(const char *format, ...)
{
  va_list args;

  va_start(args, format);
  vfprintf(stderr, format, args);
  va_end(args);

  fprintf(stderr, ": %s\n", strerror(errno));

  exit(errno);
}

void if_errno_print_and_exit(const char *format, ...)
{
  if (errno == 0)
    return;

  va_list args;

  va_start(args, format);
  vfprintf(stderr, format, args);
  va_end(args);

  fprintf(stderr, ": %s\n", strerror(errno));

  exit(errno);
}

