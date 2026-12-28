#include "compat.h"
#include "builtins/builtins.h"
#include "helpers/bcv.h"
static bool
write_shortcut(char *name, char *path)
{
    //COMPAT_PRINT("_debug_1: in write_shortcut\n");
    if (!bcv_exists())
    {
        COMPAT_FPRINT(stderr, "Error: couldn't find '~/.bcv', please, run `nf /home/yourname/.bcv`\n");
        //COMPAT_PRINT("_write_shortcut_1\n");
        return false;
    }
    if (path[0] == '~' || path[0] == '.')
    {
        COMPAT_FPRINT(stderr, "Error: Please enter a full path.\n");
        //COMPAT_PRINT("_write_shortcut_2\n");
        return false;
    }
    compat_file_t f = COMPAT_OPEN(bcv_get_file("shrx.bvs"), "r");

    //COMPAT_PRINT("_debug_2: after fopen()\n");
    //COMPAT_PRINT("_debug_3: buffer = [%s]\n", buffer);
        COMPAT_FPRINT(f, "%s>%s\n", name, path);
    COMPAT_CLOSE(f);
    COMPAT_PRINT("Successfully created shortcut '%s' for '%s'\n", name, path);
    //COMPAT_PRINT("_write_shortcut_3\n");
    return true;
}

bool
cmd_create_shortcut(int argc, char* argv[])
{
    // ---- syntax: shortcut define name dirpath | shortcut list
    bool define;
    bool list;
    char *target = bcv_get_dir();
    //COMPAT_PRINT("_target: %s\n", target);
    //COMPAT_PRINT("_argc: %d\n", argc);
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

/*static bool
shortcut_list(void)
{
    compat_file_t f = COMPAT_OPEN(bcv_get_file("shrx.bvs"), "r");
    char buffer[4100];
    while (compat_fgets(buffer, sizeof buffer, f) != NULL)
    {

    }
    return true;
}
*/
