#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include "builtins/builtins.h"
#include "flag_util.h"

static bool delete_dir(const char* pathname) {
    DIR* dir = opendir(pathname);
    if (!dir) {
        printf("Error: could not open directory '%s':\n", pathname);
        perror(NULL);
        return false;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        const char* name = entry->d_name;
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
            continue;

        char path[PATH_MAX];
        snprintf(path, sizeof(path), "%s/%s", pathname, name);

        struct stat sb;
        if (lstat(path, &sb) != 0) {
            printf("Error: could not stat '%s':\n", path);
            perror(NULL);
            closedir(dir);
            return false;
        }

        if (S_ISDIR(sb.st_mode)) {
            if (!delete_dir(path)) {
                closedir(dir);
                return false;
            }
        } else if (remove(path) != 0) {
            printf("Error: could not delete '%s':\n", path);
            perror(NULL);
            closedir(dir);
            return false;
        }
    }

    closedir(dir);

    if (rmdir(pathname) != 0) {
        printf("Error: could not remove directory '%s':\n", pathname);
        perror(NULL);
        return false;
    }

    return true;
}

bool cmd_delete(int argc, char* argv[]) {
    if (has_flag(argc, argv, "+dir")) {
        if (argc != 3) {
            printf("Error: Expected 'del +dir <directory>'\n");
            return false;
        }

        if (!delete_dir(argv[2]))
            return false;

        printf("Successfully deleted directory '%s'\n", argv[2]);
        return true;
    }

    if (argc != 2) {
        printf("Error: Expected 1 argument, got %d\n", argc - 1);
        return false;
    }

    if (remove(argv[1]) != 0) {
        printf("Error: could not delete specified file:\n");
        perror(nullptr);
        return false;
    }

    printf("Successfully deleted '%s'\n", argv[1]);
    return true;
}

