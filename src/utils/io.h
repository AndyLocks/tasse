#pragma once

[[noreturn]]
extern void print_errno_and_exit(const char* format, ...);

extern void if_errno_print_and_exit(const char *format, ...);
