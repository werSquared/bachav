#include "compat.h"
#include "builtins/builtins.h"
#include "flag_util.h"

static bool delete_dir(const char* pathname) {
    compat_dir_t dir = compat_open_dir(pathname);
    if (dir == (compat_dir_t)NULL) {
        COMPAT_PRINT("Error: could not open directory '%s':\n", pathname);
        compat_print_error(nullptr);
        return false;
    }

    compat_dirent_t entry;
    while ((entry = compat_read_dir(dir)) != NULL) {
        const char *name = compat_get_dir_entry_name(entry);
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
            continue;

        char path[compat_path_max];
        COMPAT_SNPRINTF(path, sizeof(path), "%s/%s", pathname, name);

        if (compat_is_dir(path)) {
            if (!delete_dir(path)) {
                compat_close_dir(dir);
                return false;
            }
        } else if (compat_remove(path) != 0) {
            COMPAT_PRINT("Error: could not delete '%s'\n", path);
            compat_print_error(nullptr);
            compat_close_dir(dir);
            return false;
        }
    }

    compat_close_dir(dir);

    if (compat_rmdir(pathname) != 0) {
        COMPAT_PRINT("Error: could not remove directory '%s':\n", pathname);
        compat_print_error(nullptr);
        return false;
    }

    return true;
}

bool cmd_delete(int argc, char* argv[]) {
    if (has_flag(argc, argv, "+dir")) {
        if (argc != 3) {
            COMPAT_PRINT("Error: Expected 'del +dir <directory>'\n");
            return false;
        }
        char *deleted = argv[2];
        if (!delete_dir(argv[2]))
            return false;

        COMPAT_PRINT("Successfully deleted directory '%s'\n", argv[2]);
        return true;
    }

    if (argc != 2) {
        COMPAT_PRINT("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    }

    if (compat_remove(argv[1]) != 0) {
        COMPAT_PRINT("Error: could not delete specified file:\n");
        compat_print_error(nullptr);
        return false;
    }

    COMPAT_PRINT("Successfully deleted '%s'\n", argv[1]);
    return true;
}
