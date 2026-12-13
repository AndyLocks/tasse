/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "core.h"
#include "../../src/utils/colors.h"
#include "../../src/utils/io/io.h"
#include "../../src/utils/memory/memory.h"
#include "../ignore/ignore_global_space.h"
#include "../utils/file_names/file_names.h"
#include <dirent.h>
#include <errno.h>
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
  if (dir == nullptr)
    return 1;

  if (mkdir(target_path, 0755))
    return 2;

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
      int code = cp(src_fullpath, target_fullpath);

      if (code) {
        if (isatty(STDOUT_FILENO)) {
          if (code == 1)
            fprintf(stderr,
                    SET_RED("● ") SET_BOLD("%s") "\n" SET_RED("  ┣━ ") "failed to open the directory named " SET_BOLD(
                            "%s") ": " SET_UNDERLINE("%s") "\n" SET_RED("  ┗━ ") "skipping " SET_BOLD("%s") "\n",
                    src_fullpath, src_fullpath, strerror(errno), src_fullpath);
          else if (code == 2)
            fprintf(stderr,
                    SET_RED("● ") SET_BOLD("%s") "\n" SET_RED("  ┣━ ") "failed creating a directory named " SET_BOLD(
                            "%s") ": " SET_UNDERLINE("%s") "\n" SET_RED("  ┗━ ") "skipping " SET_BOLD("%s") "\n",
                    src_fullpath, target_fullpath, strerror(errno), src_fullpath);
        } else {
          if (code == 1)
            print_errno(APP_NAME ": failed to open the directory named [%s]",
                        src_fullpath);
          else if (code == 2)
            print_errno(APP_NAME ": failed creating directory [%s]",
                        target_fullpath);

          fprintf(stderr, APP_NAME ": skipping %s\n", src_fullpath);
        }
      }
    } else if (entry->d_type == DT_LNK) {
      int result = copy_link(src_fullpath, target_fullpath);

      if (isatty(STDOUT_FILENO)) {
        if (result == 2) {
          fprintf(stderr,
                  SET_RED("● ") SET_BOLD("%s") "\n" SET_RED("  ┣━ ") "cannot get information about the link " SET_BOLD(
                          "%s") ": " SET_UNDERLINE("%s") "\n" SET_RED("  ┗━ ") "skipping " SET_BOLD("%s") "\n",
                  src_fullpath, src_fullpath, strerror(errno), src_fullpath);

          exit(1);
        }

        if (result == 3) {
          fprintf(stderr,
                  SET_RED("● ") SET_BOLD("%s") "\n" SET_RED("  ┣━ ") "cannot read the link " SET_BOLD(
                          "%s") ": " SET_UNDERLINE("%s") "\n" SET_RED("  ┗━ ") "skipping " SET_BOLD("%s") "\n",
                  src_fullpath, src_fullpath, strerror(errno), src_fullpath);

          exit(1);
        }

        if (result == 4) {
          fprintf(stderr,
                  SET_RED("● ") SET_BOLD("%s") "\n" SET_RED("  ┣━ ") "cannot copy the link " SET_BOLD(
                          "%s") "to "
                                "%s"
                                ": " SET_UNDERLINE("%s") "\n" SET_RED(
                                        "  ┗━ ") "skipping " SET_BOLD("%s") "\n",
                  src_fullpath, src_fullpath, target_fullpath, strerror(errno),
                  src_fullpath);

          exit(1);
        }

        if (result == 1) {
          fprintf(stderr, APP_NAME ": error allocating buffer\n");

          exit(1);
        }
      } else {
        if (result == 2)
          print_errno_and_exit(APP_NAME
                               ": cannot get information about the link [%s]",
                               src_fullpath);

        if (result == 3)
          print_errno_and_exit(APP_NAME ": cannot read the link [%s]",
                               src_fullpath);

        if (result == 4)
          print_errno_and_exit(APP_NAME ": cannot copy the link [%s] to [%s]",
                               src_fullpath, target_fullpath);
        if (result == 1) {
          fprintf(stderr, APP_NAME ": error allocating buffer\n");
          exit(1);
        }
      }
    } else {
      int code = copy_file(src_fullpath, target_fullpath);
      if (code) {
        if (isatty(STDOUT_FILENO)) {
          if (code == 1)
            fprintf(stderr,
                    SET_RED("● ") SET_BOLD("%s") "\n" SET_RED("  ┣━ ") "cannot open the file " SET_BOLD(
                            "%s") ": " SET_UNDERLINE("%s") "\n" SET_RED("  ┗━ ") "skipping " SET_BOLD("%s") "\n",
                    src_fullpath, src_fullpath, strerror(errno), src_fullpath);
          else if (code == 2 || code == 3)
            fprintf(stderr,
                    SET_RED("● ") SET_BOLD("%s") "\n" SET_RED("  ┣━ ") "cannot writing to " SET_BOLD(
                            "%s") ": " SET_UNDERLINE("%s") "\n" SET_RED("  ┗━ ") "skipping " SET_BOLD("%s") "\n",
                    src_fullpath, target_fullpath, strerror(errno),
                    src_fullpath);
          else if (code == 4)
            fprintf(stderr,
                    SET_RED("● ")
                            SET_BOLD("%s") "\n" SET_RED("  ┣━ ") "error reading " SET_BOLD("%s") ": " SET_UNDERLINE(
                                    "%s") "\n" SET_RED("  ┗━ ") "skipping " SET_BOLD("%s") "\n",
                    src_fullpath, src_fullpath, strerror(errno), src_fullpath);
          else
            fprintf(stderr,
                    SET_RED("● ")
                            SET_BOLD("%s") "\n" SET_RED("  ┣━ ") "error copying " SET_BOLD("%s") ": " SET_UNDERLINE(
                                    "%s") "\n" SET_RED("  ┗━ ") "skipping " SET_BOLD("%s") "\n",
                    src_fullpath, src_fullpath, strerror(errno), src_fullpath);
        } else {
          if (code == 1)
            fprintf(stderr, APP_NAME ": cannot open the file [%s]: %s\n",
                    src_fullpath, strerror(errno));
          else if (code == 2 || code == 3)
            fprintf(stderr, APP_NAME ": cannot writing to [%s]: %s\n",
                    target_fullpath, strerror(errno));
          else if (code == 4)
            fprintf(stderr, APP_NAME ": error reading [%s]: %s\n", src_fullpath,
                    strerror(errno));

          fprintf(stderr, APP_NAME ": skipping %s\n", src_fullpath);
        }

        continue;
      }

      if (isatty(STDOUT_FILENO))
        printf(SET_GREEN("● ") SET_FAINT("%s") "\n"
                                               "  └─ " SET_BOLD("%s") "\n",
               src_fullpath, target_fullpath);
      else
        printf("%s %s\n", src_fullpath, target_fullpath);
    }
  }

  return 0;
}
