#pragma once

// Owner must free the *list

typedef struct IgnoreSpace IgnoreSpace;

// Separator: \n
[[gnu::nonnull, deprecated("Use utils instead"), gnu::access(read_only, 1)]]
extern IgnoreSpace *ignore_from(char *list);

[[gnu::nonnull, gnu::access(read_only, 1), gnu::access(read_only, 2)]]
extern bool ignore(IgnoreSpace *space, const char *name);

[[gnu::nonnull]]
extern void ignore_free(IgnoreSpace *space);

// Pointer can be null
extern void ignore_safe_free(IgnoreSpace *space);

[[gnu::error("Not supported. Use helper instead")]]
extern void ignore_add(IgnoreSpace *space, const char *name);
