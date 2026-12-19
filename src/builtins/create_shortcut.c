#include <asm-generic/errno-base.h>
#include <linux/limits.h>
#include <stdio.h>
#include <string.h>
#include "builtins/builtins.h"
#include <sys/stat.h>

static bool write_shortcut(char *name, char *path)
{
    //printf("_debug_2: in write_shortcut\n");
    if (!bcv_exists())
    {
        printf("Error: couldn't find '~/.bcv', please, run `nf /home/yourname/.bcv`\n");
        //puts("_write_shortcut_1");
        return false;
    }
    if (path[0] == '~' || path[0] == '.')
    {
        printf("Error: Please enter a full path.\n");
        //puts("_write_shortcut_2");
        return false;
    }
    char *file = bcv_get_file("shrx.bvs");
    //printf("_debug_5: buffer = [%s]\n", buffer);
    FILE *f = fopen(file, "a");
    //puts("_debug_4: after fopen()");
        fprintf(f, "%s>%s\n", name, path);
    fclose(f);
    printf("Successfully created shortcut '%s' for '%s'\n", name, path);
    //puts("_write_shortcut_3");
    return true;
}
bool cmd_create_shortcut(int argc, char* argv[]) {
    // ---- syntax: shortcut define name dirpath | shortcut list
    bool define;
    bool list;
    char *target = bcv_get_dir();
    printf("target: %s\n", target);
    printf("argc: %d\n", argc);
    if (argc == 4 && strcmp(argv[1], "set") == 0) {
        define = true;
    } else if (argc == 3 && strcmp(argv[2], "list")) {
        FILE* shortcut_file;
        if (strcmp(target, ":(") == 0) shortcut_file = fopen(target, "a");
        else {
            printf("Error: No shortcuts saved yet.\n");
            return false;
        }

        char line[4100];
        while (fgets(line, sizeof line, shortcut_file) != nullptr)
            printf("%s\n", line);

    }

    if (define){
        if (strchr(argv[2], '>') == 0)
        {
            printf("Error: Shortcut names cannot contain '>'");
            return false;
        }
        return write_shortcut(argv[2], argv[3]);
    }
    return true;
}
