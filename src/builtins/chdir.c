#include <stdio.h>
#include <unistd.h>
#include "builtins/builtins.h"

bool cmd_chdir(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    }

    if (chdir(argv[1]) != 0) {
        printf("Error: could not go to directory %s", argv[1]);
        return false;
    }

    return true;
}

