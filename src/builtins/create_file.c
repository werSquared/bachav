#include "builtins/builtins.h"
#include "compat.h"

bool cmd_create_file(int argc, char* argv[]) {
    if (argc != 2) {
        COMPAT_PRINT("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    }

    compat_file_t file = COMPAT_OPEN(argv[1], COMPAT_O_WRITE);

    if (file == (compat_file_t)NULL) {
        COMPAT_PRINT("Unknown error creating file\n");
        return false;
    } else {
        COMPAT_CLOSE(file);
        COMPAT_PRINT("Successfully created '%s'\n", argv[1]);
        return true;
    }

    return false;
}

