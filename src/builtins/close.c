#include "compat.h"
#include "builtins/builtins.h"

bool cmd_close(int argc, char* argv[]) {
    exit(compat_exit_success);
    return true;
}

