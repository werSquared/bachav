#include <stdlib.h>
#include "builtins/builtins.h"

bool cmd_close(int argc, char* argv[]) {
    exit(EXIT_SUCCESS);
    return true;
}

