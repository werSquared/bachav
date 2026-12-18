#include <stdio.h>
#include <unistd.h>
#include "builtins/builtins.h"

bool cmd_show_dir(int argc, char* argv[]) {
    char cwd[512];

    if (getcwd(cwd, sizeof(cwd)) != nullptr) {
        printf("Current directory: %s\n", cwd);
        return true;
    } else {
        printf("Error: Could not retrieve current working directory\n");
        return false;
    }
}

