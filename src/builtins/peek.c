#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include "builtins/builtins.h"
#include "flag_util.h"
#include "helpers/bcv.h"
static char* swap_shortcut()
{
    if (!bcv_exists()) return ":(";
    char* file = bcv_get_file("shrx.bvs");
    FILE *f = fopen(file, "r");
        // nevermind I give up -- wer
    fclose(f);

}

bool cmd_peek(int argc, char *argv[]) {
    if (argc < 2)
        argv[1] = ".";

    bool hasflags = check_flags_present(argc, argv);
    bool flag_long = has_flag(argc, argv, "+long");
    bool flag_dir = has_flag(argc, argv, "+dir");
    short flag_count = get_flag_count(argc, argv);
    DIR *dir = nullptr;

    if (flag_count == 0) {
        dir = opendir(argv[1]);
    } else if (flag_count == 1 && argc != 3) {
        printf("Error: Expected 2 arguments, got %d\n", argc-1);
        return false;
    } else if (flag_count == 1) {
        dir = opendir(argv[2]);
    } else if (flag_count >= 2){
        puts("Error: Too many flags");
        return false;
    }

    if (!dir) {
        printf("Error: could not peek inside '%s'\n", argv[1]);
        perror(nullptr);
        return false;
    }

    if (flag_count == 1 && argc == 3) {
        //printf("DEBUG-2: argc =%d\n", argc);
        printf("Showing contents of '%s'\n", argv[2]);
    } else if (flag_count == 0) {
        printf("Showing contents of '%s'\n", argv[1]);
    } else if (flag_count > 1) {
        puts("Error: Too many flags");
        return false;
    }

    struct dirent *entry;
    int i = 0;
    if (flag_long) {
        while ((entry = readdir(dir)) != nullptr) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
                continue;
            printf("%s\n", entry->d_name);
        }

        return true;
    } else if (flag_dir) {
        char path[PATH_MAX];

        while ((entry = readdir(dir)) != nullptr) {
            struct stat sb;
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
                continue;

            snprintf(path, sizeof path, "%s/%s", argv[2], entry->d_name);
            if (stat(entry->d_name, &sb) == -1)
                continue;

            if (!S_ISDIR(sb.st_mode))
                continue;

            printf("%s\n", entry->d_name);
        }
    } else {
        while ((entry = readdir(dir)) != nullptr) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
                continue;

            printf("%s", entry->d_name);
            i++;

            if (i % 6 != 0)
                printf("  ");
            else
                printf("\n");
        }

        printf("\n");
        closedir(dir);

        return true;
    }

    closedir(dir);
    return true;
}
