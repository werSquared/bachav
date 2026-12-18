#include <stdio.h>
#include <string.h>
#include "builtins/builtins.h"

static bool write_shortcut(const char* name, const char* dir) {
    FILE* f = fopen("./data/shrx.bvs", "a");

    if (f == NULL) {
        printf("Something went wrong trying to save your shortcut.\n");
        return false;
    }

    fprintf(f, "%s>%s\n", name, dir);
    fclose(f);

    return true;
}

bool cmd_create_shortcut(int argc, char* argv[]) {
    // ---- syntax: shortcut define name dirpath | shortcut list
    bool define;
    bool list;

    if (argc == 3 && strcmp(argv[1], "define")) {
        define = true;
    } else if (argc == 2 && strcmp(argv[2], "list")) {
        FILE* shortcut_file = fopen("./data/shrx.bvs", "r");
        if (shortcut_file == nullptr) {
            printf("Error: No shortcuts saved yet.\n");
            return false;
        }

        char line[4100];
        while (fgets(line, sizeof line, shortcut_file) != nullptr)
            printf("%s\n", line);

        fclose(shortcut_file);
    }

    if (define) {
        bool succeeded = write_shortcut(argv[2], argv[3]);
        if (!succeeded) {
            puts("Something went wrong trying to save your shortcut");
            return false;
        }
    }

    return true;
}

