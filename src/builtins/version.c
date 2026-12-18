#include <stdio.h>
#include "builtins/builtins.h"

bool cmd_version(int argc, char* argv[]) {
    if (argc == 1) {
        puts("v1.3.0 (indev)");
        return true;
    } else if (argc > 2) {
        printf("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    } else {
        char* arg = argv[1];
        if (arg[0] != '+') {
            printf("Error: expected a flag\n");
            return false;
        } else {
            const unsigned short G       = 4;
            const unsigned short year    = 2026;
            const unsigned short month   = 12;
            const unsigned short release = 3;
            const char*          state   = "indev";
            const char*          tag     = "feat";

            printf("%hu_%hu.%hu_r%hu-%s.%s\n",
                G,  year, month, release,
                state, tag);

            return true;
        }
    }
}
