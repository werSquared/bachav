#include "compat.h"

#ifdef SKLAPA_C
#include <sklapa/console.h>
#include <sklapa/fs.h>
#else
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <limits.h>
#endif

const size_t compat_path_max =
#ifdef SKLAPA_C
    dir_entry_max_path_len
#else
    PATH_MAX
#endif
    ;

const int compat_exit_success =
#ifdef SKLAPA_C
    0
#else
    EXIT_SUCCESS
#endif
    ;

[[nodiscard]]
char *
compat_fgets(char *nonnull buffer,
             int size,
             compat_file_t stream)
{
#ifdef SKLAPA_C
    return get(stream, buffer, size) < 0 ? nullptr : buffer;
#else
    return fgets(buffer, size, stream);
#endif
}

[[nodiscard]]
int
compat_chdir(const char *path)
{
#ifdef SKLAPA_C
    return set_current_dir(path);
#else
    return chdir(path);
#endif
}

[[nodiscard]]
int
compat_mkdir(const char *path,
             uint32_t mode)
{
#ifdef SKLAPA_C
    return create(path, DIR_ENTRY_DIR);
#else
    return mkdir(path, mode);
#endif
}

[[nodiscard]]
int
compat_rmdir(const char *path)
{
    return remove(path);
}

[[nodiscard]]
int
compat_is_dir(const char *path)
{
#ifdef SKLAPA_C
    fd_t fd = open(path, 0);
    if (fd < 0)
        return -1;

    struct dir_entry_info info;
    if (entry_info(fd, &info) < 0)
        return -1;

    return info.kind;
#else
    struct stat st;

    if (stat(path, &st) != 0)
        return -1;

    return S_ISDIR(st.st_mode) ? 1 : 0;
#endif
}

[[nodiscard]]
int
compat_remove(const char *path)
{
    return remove(path);
}

[[nodiscard]]
compat_dir_t
compat_open_dir(const char *path)
{
#ifdef SKLAPA_C
    return open(path, OPEN_DIR);
#else
    return opendir(path);
#endif
}

[[nodiscard]]
compat_dirent_t
compat_read_dir(compat_dir_t dir)
{
#ifdef SKLAPA_C
    static struct dir_entry_info info;
    if (read((uintptr_t)dir, &info, sizeof info) < sizeof info)
        return nullptr;
    return &info;
#else
    return readdir((void *)dir);
#endif
}

[[nodiscard]]
const char *nullable
compat_get_dir_entry_name(const void *dir_entry)
{
#ifdef SKLAPA_C

    const struct dir_entry_info *info = dir_entry;
    if (info == nullptr)
        return nullptr;
    return info->name;
#else
    struct dirent *dentry = (void *)dir_entry;
    return dentry->d_name;
#endif
}

void
compat_close_dir(compat_dir_t dir)
{
#ifdef SKLAPA_C
    (void)dir;
#else
    closedir((void *)dir);
#endif
}

[[nodiscard]]
char *nonnull
compat_get_cwd(char *buf,
               size_t size)
{
#ifdef SKLAPA_C
    return get_current_dir(buf) < 0 ? nullptr : buf;
#else
    return getcwd(buf, size);
#endif
}

void
compat_clear_screen(void)
{
#ifdef SKLAPA_C
    clear();
#else
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

void
compat_print_error(const char *nullable msg)
{
#ifdef SKLAPA_C
    print_str(msg);
#else
    perror(msg);
#endif
}

