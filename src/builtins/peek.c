#include "compat.h"
#include "builtins/builtins.h"
#include "flag_util.h"
#include <stdlib.h>

bool cmd_peek(int argc, char *argv[]) {
    const short flag_count = get_flag_count(argc, argv);
    if (argc < 2)
        argv[1] = ".";
    // I'm not sure that this works -- wer
    else if (argc >= 2)
        argv[argc] = ".";

    bool hasflags = check_flags_present(argc, argv);
    bool flag_long = has_flag(argc, argv, "+long");
    bool flag_dir = has_flag(argc, argv, "+dir");
    bool flag_file = has_flag(argc, argv, "+file");
    compat_dir_t dir = (compat_dir_t)NULL;
    if (!hasflags && strcmp(argv[1], "\\\\") == 0 )
        argv[1] = getenv("HOME");
    else if (strcmp(argv[argc-1], "\\\\" ) == 0 )
        argv[argc-1] = getenv("HOME");

    if (flag_count == 0) {
        dir = compat_open_dir(argv[1]);
    } /*else if (flag_count == 1 && argc != 3) {
        COMPAT_PRINT("Error: Expected 2 arguments, got %d\n", argc-1);
        return false;*/
    else if (flag_count == 1) {
        dir = compat_open_dir(argv[2]);
    } else if (flag_dir && flag_long){
        COMPAT_PUTS("Error: flag '+dir' isn't compatible with '+long'\n");
        return false;
    }

    if (!dir) {
        COMPAT_PRINT("Error: could not peek inside '%s'\n", argv[1]);
        compat_print_error(nullptr);
        return false;
    }

    if (flag_count == 1 && argc == 3) {
        COMPAT_PRINT("Showing contents of '%s'\n", argv[2]);
    }
    else if (flag_count == 0) {
        COMPAT_PRINT("Showing contents of '%s'\n", argv[1]);
    }
    else if (flag_count > 1)
    {
        COMPAT_PUTS("Error: Too many flags\n");
        return false;
    }
    else
    {
        COMPAT_PUTS("Showing contents of '.'\n");
    }

    compat_dirent_t entry;
    int i = 0;
    if (flag_long) {
        while ((entry = compat_read_dir(dir)) != nullptr) {
            const char *name = compat_get_dir_entry_name(entry);
            if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
                continue;
            COMPAT_PRINT("%s\n", name);
        }

        return true;
    } else if (flag_dir) {
        char path[compat_path_max];

        while ((entry = compat_read_dir(dir)) != nullptr) {
            const char *name = compat_get_dir_entry_name(entry);
            if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
                continue;

            COMPAT_SNPRINTF(path, sizeof path, "%s/%s", argv[2], name);

            if (!compat_is_dir(path))
                continue;

            COMPAT_PRINT("%s\n", name);
        }
    } else {
        while ((entry = compat_read_dir(dir)) != nullptr) {
            const char *name = compat_get_dir_entry_name(entry);
            if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
                continue;

            COMPAT_PRINT("%s", name);
            i++;

            if (i % 6 != 0)
                COMPAT_PRINT("  ");
            else
                COMPAT_PRINT("\n");
        }

        COMPAT_PRINT("\n");
        compat_close_dir(dir);

        return true;
    }

    compat_close_dir(dir);
    return true;
}
