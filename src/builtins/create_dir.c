#include "compat.h"
#include "builtins/builtins.h"

bool cmd_create_dir(int argc, char* argv[]) {
    if (argc != 2) {
        COMPAT_PRINT("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    }

    int result = compat_mkdir(argv[1], COMPAT_DIR_MODE);
    if (result != 0) {
        COMPAT_PRINT("Error: Could not create specified directory\n");
        return false;
    } else {
        COMPAT_PRINT("Sucessfully created directory '%s'\n", argv[1]);
        return true;
    }
}
