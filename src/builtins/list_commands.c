#include "builtins/builtins.h"
#include "compat.h"

bool cmd_list_commands(int argc, char* argv[]) {
    if (argc != 1)
        return true;

    for (int i = 0; i < builtin_commands_length; i++)
        COMPAT_PRINT("%s: %s\n", builtin_commands[i].name, builtin_commands[i].help);

    return true;
}

