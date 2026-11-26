#pragma once

#define RESET 0

extern void ioerr_set(int errno);
extern int ioerr_get();

// If there was an error, print it and exit, otherwise return
extern void print_and_exit();
