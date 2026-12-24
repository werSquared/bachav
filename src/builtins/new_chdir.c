#include "builtins/builtins.h"
#include "compat.h"

bool cmd_new_chdir(int argc, char* argv[]) {
    if (argc != 2) {
        COMPAT_PRINT("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    }

    if (!cmd_create_dir(argc, argv)) {
        COMPAT_PRINT("Something went wrong while making the new directory.\n");
        return false;
    }

    if (!cmd_chdir(argc, argv)) {
        COMPAT_PRINT("Something went wrong while trying to access the new directory.\n");
        return false;
    }

    return true;
}


