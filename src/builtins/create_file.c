#include <stdio.h>
#include "builtins/builtins.h"

bool cmd_create_file(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    }

    FILE* file = fopen(argv[1], "w");

    if (file == nullptr) {
        printf("Unknown error creating file\n");
        return false;
    } else {
        fclose(file);
        printf("Successfully created '%s'\n", argv[1]);
        return true;
    }

    return false;
}

