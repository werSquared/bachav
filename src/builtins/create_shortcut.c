#include "builtins/builtins.h"
#include "compat.h"

static bool write_shortcut(const char* name, const char* dir) {
    compat_file_t file = COMPAT_OPEN("./data/shrx.bvs", COMPAT_O_APPEND);

    if (file == (compat_file_t)NULL) {
        COMPAT_PRINT("Something went wrong trying to save your shortcut.\n");
        return false;
    }

    COMPAT_FPRINT(file, "%s>%s\n", name, dir);
    COMPAT_CLOSE(file);

    return true;
}

bool cmd_create_shortcut(int argc, char* argv[]) {
    // ---- syntax: shortcut define name dirpath | shortcut list
    bool define;
    bool list;

    if (argc == 3 && strcmp(argv[1], "define")) {
        define = true;
    } else if (argc == 2 && strcmp(argv[2], "list")) {
        compat_file_t shortcut_file = COMPAT_OPEN("./data/shrx.bvs", COMPAT_O_READ);
        if (shortcut_file == (compat_file_t)NULL) {
            COMPAT_PRINT("Error: No shortcuts saved yet.\n");
            return false;
        }

        char line[4100];
        while (compat_fgets(line, sizeof line, shortcut_file) != nullptr)
            COMPAT_PRINT("%s\n", line);

        COMPAT_CLOSE(shortcut_file);
    }

    if (define) {
        bool succeeded = write_shortcut(argv[2], argv[3]);
        if (!succeeded) {
            COMPAT_PRINT("Something went wrong trying to save your shortcut\n");
            return false;
        }
    }

    return true;
}

