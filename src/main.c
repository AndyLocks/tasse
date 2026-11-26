#include "error/io_err.h"
#include "ignore/ignore.h"
#include "ignore/utils/ignore_io.h"
#include "io.h"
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
    } else {
      printf("Copy [%s] to [%s]\n", src_fullpath, target_fullpath);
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

int main(int argc, char *argv[])
{
  if (argc != 3) {
    printf("Usage: tasse <DIRECTORY> <TARGET>\n");
    return 1;
  }

  char *src = argv[1];
  char *target = argv[2];
  char *name = file_name(src);
  char *fullpath = file_concat(src, ".tasseignore");

  space = ignore_from_file(fullpath, ioerr_set);

  free(fullpath);

  if (space == nullptr) {
    print_and_exit();
  }

  struct stat st1, st2;

  if (stat(target, &st1) == -1) {
    perror("Error opening target");
    ignore_safe_free(space);

    return 1;
  }

  char *target_fullpath = file_concat(target, name);

  if (stat(src, &st1) == -1) {
    perror("Error opening source directory");
    ignore_safe_free(space);
    free(target_fullpath);
    return 1;
  }

  if (stat(target, &st2) == -1) {
    perror("Error opening source directory");
    ignore_safe_free(space);
    free(target_fullpath);
    return 1;
  }

  if (st1.st_dev == st2.st_dev && st1.st_ino == st2.st_ino) {
    fprintf(stderr,
            "Trying to copy the template to the template directory: stopping\n");
    ignore_safe_free(space);
    free(target_fullpath);
    return 1;
  }

  if (!stat(target_fullpath, &st2)) {
    fprintf(stderr, "The target directory already exists: stopping\n");
    ignore_safe_free(space);
    free(target_fullpath);
    return 1;
  }

  if (st1.st_dev == st2.st_dev && st1.st_ino == st2.st_ino) {
    fprintf(stderr,
            "The template directory and the target directory are the same files: stopping\n");
    ignore_safe_free(space);
    free(target_fullpath);
    return 1;
  }

  int ret = cp(src, target_fullpath);

  ignore_safe_free(space);
  free(target_fullpath);

  return ret;
}
