#include "builtins/builtins.h"
#include "compat.h"

bool cmd_version(int argc, char* argv[]) {
    if (argc == 1)
    {
    // you should always check this is up to date before pushing -- wer
        COMPAT_PRINT("v1.3.0 (indev)\n");
        return true;
    }
    else
    {
        COMPAT_PRINT("Error: `versioon` command does not support flags or arguments\n");
        return false;
    }
}
