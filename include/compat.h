#pragma once

#include <stdint.h>
#include <stddef.h>

extern const size_t compat_path_max;
extern const int compat_exit_success;

#ifdef SKLAPA_C
typedef int compat_file_t;
typedef int compat_dir_t;
typedef void *compat_dirent_t;

#include <sklapa/fmt.h>
#include <sklapa/console.h>
#include <sklapa/proc.h>
#include <sklapa/str.h>
#include <sklapa/fs.h>
#define COMPAT_PRINT print
#define COMPAT_FPRINT fprint
#define COMPAT_PUTS print_str
#define COMPAT_OPEN open
#define COMPAT_SNPRINTF sprint
#define COMPAT_CLOSE close
#define COMPAT_O_WRITE OPEN_WRITE
#define COMPAT_O_APPEND OPEN_WRITE
#define COMPAT_O_READ OPEN_READ
#define COMPAT_DIR_MODE 0o0755
#define COMPAT_STDIN 0
#else
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef FILE *compat_file_t;
typedef DIR *compat_dir_t;
typedef struct dirent *compat_dirent_t;
#define COMPAT_PRINT printf
#define COMPAT_FPRINT fprintf
#define COMPAT_PUTS(__str) printf("%s", __str)
#define COMPAT_OPEN fopen
#define COMPAT_CLOSE fclose
#define COMPAT_O_WRITE "w"
#define COMPAT_O_APPEND "a"
#define COMPAT_SNPRINTF snprintf
#define COMPAT_O_READ "r"
#define COMPAT_DIR_MODE 0755
#define COMPAT_FGETS fgets
#define COMPAT_STDIN stdin
#endif

[[nodiscard]]
char *
compat_fgets(char *nonnull buffer,
             int size,
             compat_file_t stream);

[[nodiscard]]
int
compat_chdir(const char *nonnull path);

[[nodiscard]]
int
compat_mkdir(const char *nonnull path,
             uint32_t mode);

[[nodiscard]]
int
compat_rmdir(const char *nonnull path);

[[nodiscard]]
int
compat_is_dir(const char *nonnull path);

[[nodiscard]]
int
compat_remove(const char *nonnull path);

[[nodiscard]]
compat_dir_t
compat_open_dir(const char *nonnull path);

[[nodiscard]]
compat_dirent_t
compat_read_dir(compat_dir_t dir);

[[nodiscard]]
const char *nullable
compat_get_dir_entry_name(const void *nonnull dir_entry);

void
compat_close_dir(compat_dir_t dir);

[[nodiscard]]
char *nonnull
compat_get_cwd(char *nonnull buf,
               size_t size);

void
compat_clear_screen(void);

void
compat_print_error(const char *nullable msg);

