#include "builtins/builtins.h"
#include "compat.h"

bool cmd_chdir(int argc, char* argv[]) {
    if (argc != 2) {
        COMPAT_PRINT("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    }
    if (strcmp(argv[1], "\\\\") == 0 )
    {
        argv[1] = getenv("HOME");
    }
    if (compat_chdir(argv[1]) != 0) {
        COMPAT_PRINT("Error: could not go to directory %s\n", argv[1]);
        return false;
    }

    return true;
}
