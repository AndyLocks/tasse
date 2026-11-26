#include "error/io_err.h"
#include "ignore/ignore.h"
#include "ignore/utils/ignore_io.h"
#include <assert.h>
#include <dirent.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct dirent ENT;

static int level = 0;
static IgnoreSpace *space = nullptr;

int print_dir_content(char *path)
{
  DIR *dir = opendir(path);

  if (dir == nullptr) {
    fprintf(stderr, "Failed to open the directory named [%s]: %s\n", path,
            strerror(errno));

    return 1;
  }

  ENT *entry;
  int current_level = level;

  while ((entry = readdir(dir)) != nullptr) {
    if (!(space == nullptr || !ignore(space, entry->d_name)) ||
        !strcmp(entry->d_name, ".") || !strcmp(entry->d_name, "..") ||
        !strcmp(entry->d_name, ".tasseignore"))
      continue;

    printf("%*s%s\n", current_level * 3, "", entry->d_name);

    if (entry->d_type == DT_DIR) {
      int len = strlen(path) + strlen(entry->d_name) + 2;

      char *fullpath = malloc(len);
      snprintf(fullpath, len, "%s/%s", path, entry->d_name);

      level++;
      print_dir_content(fullpath);
      level--;

      free(fullpath);
    }
  }

  if (closedir(dir) != 0) {
    fprintf(stderr, "Failed to close the directory named [%s]: %s\n", path,
            strerror(errno));
    return 2;
  }

  return 0;
}

int main(int argc, char *argv[])
{
  if (argc != 2) {
    printf("Usage: tasse <DIRECTORY>\n");
    return 1;
  }

  char *path = argv[1];
  int len = strlen(path) + sizeof(".tasseignore") + 1;
  char *fullpath = malloc(len);

  snprintf(fullpath, len, "%s/%s", path, ".tasseignore");

  space = ignore_from_file(fullpath, ioerr_set);

  free(fullpath);

  if (space == nullptr) {
    print_and_exit();
  }

  int ret = print_dir_content(path);

  if (space != nullptr)
    ignore_free(space);

  return ret;
}
