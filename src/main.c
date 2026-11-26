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
#include <sys/stat.h>

typedef struct dirent ENT;

static IgnoreSpace *space = nullptr;

int copy_file(const char *src, const char *target)
{
  FILE *source = fopen(src, "rb");
  if (!source) {
    fprintf(stderr, "Cannot open the file [%s]: %s\n", src, strerror(errno));
    return 1;
  }

  FILE *destination = fopen(target, "wb");
  if (!destination) {
    fprintf(stderr, "Cannot open the file [%s]: %s\n", src, strerror(errno));
    fclose(source);
    return 1;
  }

  char buffer[64 * 1024];
  size_t bytes;

  int result = 0;

  while ((bytes = fread(buffer, 1, sizeof(buffer), source)) > 0) {
    if (fwrite(buffer, 1, bytes, destination) != bytes) {
      fprintf(stderr, "Error writing to [%s]: %s\n", target, strerror(errno));
      result = 1;
      break;
    }
  }

  if (ferror(source)) {
    fprintf(stderr, "Error reading [%s]: %s\n", src, strerror(errno));
    result = 1;
  }

  if (fclose(destination) != 0) {
    perror("Close destination");
    result = 1;
  }

  if (fclose(source) != 0) {
    perror("Close source");
    result = 1;
  }

  return result;
}

int cp(const char *src_path, const char *target_path)
{
  DIR *dir = opendir(src_path);
  if (dir == nullptr) {
    fprintf(stderr, "Failed to open the directory named [%s]: %s\n", src_path,
            strerror(errno));

    return 1;
  }

  struct stat st;
  if (stat(target_path, &st) && mkdir(target_path, 0755)) {
    fprintf(stderr, "Failed creating directory [%s]: %s\n", target_path,
            strerror(errno));
    return 6;
  }

  ENT *entry;
  while ((entry = readdir(dir)) != nullptr) {
    if (!(space == nullptr || !ignore(space, entry->d_name)) ||
        !strcmp(entry->d_name, ".") || !strcmp(entry->d_name, "..") ||
        !strcmp(entry->d_name, ".tasseignore"))
      continue;

    int src_len = strlen(src_path) + strlen(entry->d_name) + 2;
    char *src_fullpath = malloc(src_len);
    snprintf(src_fullpath, src_len, "%s/%s", src_path, entry->d_name);

    int target_len = strlen(target_path) + strlen(entry->d_name) + 2;
    char *target_fullpath = malloc(target_len);
    snprintf(target_fullpath, target_len, "%s/%s", target_path, entry->d_name);

    if (entry->d_type == DT_DIR) {
      if (cp(src_fullpath, target_fullpath)) {
        fprintf(stderr, "Skipping %s\n", src_fullpath);
      }
    } else {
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
    return 2;
  }

  return 0;
}

int main(int argc, char *argv[])
{
  if (argc != 3) {
    printf("Usage: tasse <DIRECTORY> <TARGET>\n");
    return 1;
  }

  char *src = argv[1];
  char *target = argv[2];

  int len = strlen(src) + sizeof(".tasseignore") + 1;
  char *fullpath = malloc(len);
  snprintf(fullpath, len, "%s/%s", src, ".tasseignore");

  space = ignore_from_file(fullpath, ioerr_set);

  free(fullpath);

  if (space == nullptr) {
    print_and_exit();
  }

  int ret = cp(src, target);

  if (space != nullptr)
    ignore_free(space);

  return ret;
}
