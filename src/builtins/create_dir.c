#include <stdio.h>
#include <sys/stat.h>
#include "builtins/builtins.h"

bool cmd_create_dir(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    }

    int result = mkdir(argv[1], 0755);
    if (result != 0) {
        printf("Error: Could not create specified directory\n");
        return false;
    } else {
        printf("Sucessfully created directory '%s'\n", argv[1]);
        return true;
    }
}


