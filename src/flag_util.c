#include <stdbool.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <string.h>
#include <limits.h>

bool has_flag(int argc, char* argv[], char* flag) {
    for (int i = 0; i < argc; i++)
      if (strcmp(flag, argv[i]) == 0)
          return true;

    return false;
}

bool check_flags_present(int argc, char* argv[]) {
    char* current;

    for (int i = 0; i < argc; i++) {
        current = argv[i];
        if (current[0] == '+')
            return true;
    }

    return false;
}

short get_flag_count(int argc, char* argv[]) {
    short count = 0;
    char* current;

    for (int i = 0; i < argc; i++) {
        current = argv[i];
        if (current[0] == '+')
            count++;
    }

    return count;
}

