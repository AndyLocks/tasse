#include "core.h"
#include "../../src/utils/colors.h"
#include "../../src/utils/io/io.h"
#include "../../src/utils/memory/memory.h"
#include "../ignore/ignore_global_space.h"
#include "../utils/file_names/file_names.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

typedef struct dirent ENT;

static void close_dir(DIR **dir)
{
  if (*dir == nullptr)
    return;

  closedir(*dir);
  *dir = nullptr;
}

int cp(const char *src_path, const char *target_path)
{
  DIR *dir [[gnu::cleanup(close_dir)]] = opendir(src_path);
  if (dir == nullptr) {
    print_errno(APP_NAME ": failed to open the directory named [%s]", src_path);

    return 1;
  }

  if (mkdir(target_path, 0755)) {
    print_errno(APP_NAME ": failed creating directory [%s]", target_path);

    return 1;
  }

  IgnoreSpace *space = ignore_global_get();

  ENT *entry;
  while ((entry = readdir(dir)) != nullptr) {
    if (!(space == nullptr || !ignore(space, entry->d_name)) ||
        !strcmp(entry->d_name, ".") || !strcmp(entry->d_name, "..") ||
        !strcmp(entry->d_name, ".tasseignore") ||
        !strcmp(entry->d_name, ".git"))
      continue;

    char *src_fullpath [[gnu::cleanup(clean_char)]] =
            file_concat(src_path, entry->d_name);
    char *target_fullpath [[gnu::cleanup(clean_char)]] =
            file_concat(target_path, entry->d_name);

    if (entry->d_type == DT_DIR) {
      if (cp(src_fullpath, target_fullpath)) {
        fprintf(stderr, APP_NAME ": skipping %s\n", src_fullpath);
      }
    } else if (entry->d_type == DT_LNK) {
      int result = copy_link(src_fullpath, target_fullpath);

      if (result == 2)
        print_errno_and_exit(APP_NAME
                             ": cannot get information about the link [%s]",
                             src_fullpath);

      if (result == 3)
        print_errno_and_exit(APP_NAME ": cannot read the link [%s]",
                             src_fullpath);

      if (result == 4)
        print_errno_and_exit(APP_NAME ": cannot copy the link [%s -> %s]",
                             src_fullpath, target_fullpath);
      if (result == 1) {
        fprintf(stderr, APP_NAME ": error allocating buffer\n");
        exit(1);
      }
    } else {
      if (isatty(STDOUT_FILENO))
        printf(SET_FAINT("%s ") SET_GREEN("->") SET_BOLD(" %s\n"), src_fullpath,
               target_fullpath);
      else
        printf("%s %s\n", src_fullpath, target_fullpath);

      if (copy_file(src_fullpath, target_fullpath)) {
        fprintf(stderr, APP_NAME ": skipping %s\n", src_fullpath);
      }
    }
  }

  return 0;
}
