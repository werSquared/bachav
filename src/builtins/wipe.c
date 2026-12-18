#include <stdio.h>
#include "builtins/builtins.h"

bool cmd_wipe(int argc, char* argv[]) {
    printf("\033[2J\033[H");
    return true;
}

