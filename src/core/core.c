#include "core.h"
#include "../../src/utils/io.h"
#include "../utils/file_names.h"
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

typedef struct dirent ENT;

static IgnoreSpace *space = nullptr;

void core_set_space(IgnoreSpace *_space)
{
  space = _space;
}

int cp(const char *src_path, const char *target_path)
{
  DIR *dir = opendir(src_path);
  if (dir == nullptr) {
    fprintf(stderr, "Failed to open the directory named [%s]: %s\n", src_path,
            strerror(errno));

    return 1;
  }

  if (mkdir(target_path, 0755)) {
    fprintf(stderr, "Failed creating directory [%s]: %s\n", target_path,
            strerror(errno));
    return 1;
  }

  ENT *entry;
  while ((entry = readdir(dir)) != nullptr) {
    if (!(space == nullptr || !ignore(space, entry->d_name)) ||
        !strcmp(entry->d_name, ".") || !strcmp(entry->d_name, "..") ||
        !strcmp(entry->d_name, ".tasseignore"))
      continue;

    char *src_fullpath = file_concat(src_path, entry->d_name);
    char *target_fullpath = file_concat(target_path, entry->d_name);

    if (entry->d_type == DT_DIR) {
      if (cp(src_fullpath, target_fullpath)) {
        fprintf(stderr, "Skipping %s\n", src_fullpath);
      }
    } else if (entry->d_type == DT_LNK) {
      int result = copy_link(src_fullpath, target_fullpath);

      if (result == 2)
        print_errno_and_exit("Cannot get information about the link [%s]", src_fullpath);

      if (result == 3)
        print_errno_and_exit("Cannot read the link [%s]", src_fullpath);

      if (result == 4)
        print_errno_and_exit("Cannot copy the link [%s -> %s]", src_fullpath,
                             target_fullpath);
      if (result == 1) {
        fprintf(stderr, "Error allocating buffer\n");
        exit(1);
      }
    } else {
      printf("%s -> %s\n", src_fullpath, target_fullpath);
      if (copy_file(src_fullpath, target_fullpath) == -1) {
        fprintf(stderr, "Skipping %s\n", src_fullpath);
      }
    }

    free(src_fullpath);
    free(target_fullpath);
  }

  if (closedir(dir) != 0) {
    fprintf(stderr, "Failed to close the directory named [%s]: %s\n", src_path,
            strerror(errno));
    return 1;
  }

  return 0;
}
