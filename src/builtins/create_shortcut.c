#include "compat.h"
#include "builtins/builtins.h"
#include "helpers/bcv.h"
static bool write_shortcut(char *name, char *path)
{
    COMPAT_PRINT("_debug_2: in write_shortcut\n");
    if (!bcv_exists())
    {
        COMPAT_FPRINT(stderr, "Error: couldn't find '~/.bcv', please, run `nf /home/yourname/.bcv`\n");
        COMPAT_PRINT("_write_shortcut_1\n");
        return false;
    }
    if (path[0] == '~' || path[0] == '.')
    {
        COMPAT_FPRINT(stderr, "Error: Please enter a full path.\n");
        COMPAT_PRINT("_write_shortcut_2\n");
        return false;
    }
    char *target = bcv_get_dir();
    char *file = "shrx.bvs";
    char *shortcuts;
    char buffer[512];
    strcpy(buffer, target);
    strcat(buffer, "/");
    strcat(buffer, file);
    COMPAT_PRINT("_debug_5: buffer = [%s]\n", buffer);
    compat_file_t f = fopen(buffer, "a");
    COMPAT_PRINT("_debug_4: after fopen()\n");
        COMPAT_FPRINT(f, "%s>%s\n", name, path);
    COMPAT_CLOSE(f);
    COMPAT_PRINT("Successfully created shortcut '%s' for '%s'\n", name, path);
    COMPAT_PRINT("_write_shortcut_3\n");
    return true;
}
bool cmd_create_shortcut(int argc, char* argv[]) {
    // ---- syntax: shortcut define name dirpath | shortcut list
    bool define;
    bool list;
    char *target = bcv_get_dir();
    COMPAT_PRINT("target: %s\n", target);
    COMPAT_PRINT("argc: %d\n", argc);
    if (argc == 4 && strcmp(argv[1], "set") == 0) {
        define = true;
    } else if (argc == 3 && strcmp(argv[2], "list")) {
        compat_file_t  shortcut_file;
        if (strcmp(target, ":(") == 0) shortcut_file = fopen(target, "a");
        else {
            COMPAT_PRINT("Error: No shortcuts saved yet.\n");
            return false;
        }

        char line[4100];
        while (compat_fgets(line, sizeof line, shortcut_file) != nullptr)
            COMPAT_PRINT("%s\n", line);

    }

    if (define)
        return write_shortcut(argv[2], argv[3]);

    return true;
}
