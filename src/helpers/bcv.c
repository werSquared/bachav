#include <errno.h>
#include <stdio.h>
#include <limits.h>
#include <sys/stat.h>
//#include "builtins/builtins.h"
#include <stdlib.h>
#include <string.h>
char *bcv_get_dir()
{
    // debug
    //puts("_debug_1: in bcv_get_dir()");
    const char *home = getenv("HOME");
    if (!home || !*home)
    {
        //puts("_bcv_get_dir_1");
        printf("Error: HOME is not set.\n");
        return ":(";
    }
    char path[PATH_MAX];
    int n = snprintf(path, sizeof path, "%s/.bcv", home);
    if (n < 0 || (size_t)n >= sizeof path)
    {
        fprintf(stderr, "Error: path too long.\n");
        //puts("_bcv_get_dir_2");
        return ":(";
    }
    char *_path = path;
    if (mkdir(path, 0700) == 0 )
    {
        //puts("_bcv_get_dir_3");
        return _path;
    }
    if (errno == EEXIST) {

        //puts("_bcv_get_dir_4");
        return _path; // "already exists"
    }
    perror(NULL);
    //puts("_bcv_get_dir_5");
    return ":(";
}
bool bcv_exists()
{
    //puts("_debug_3: in bcv_exists()");
    char* result = bcv_get_dir();
    if (strcmp(result, ":(") == 0)
    {
    //    puts("_bcv_exists_1");
        return false;
    }
    //puts("_bcv_exists_2");
    return true;
}
char *bcv_get_file(char* file)
{
    char* main = bcv_get_dir();
    char *shortcuts;
    char buffer[512];
    strcpy(buffer, main);
    strcat(buffer, "/");
    strcat(buffer, file);
    char *result = buffer;
    return result;
}
char *bcv_get_shrx_name()
{
    char* file = bcv_get_file("shrx.bvs");
    FILE* f = fopen(file, "r");
    char buffer[4100];
    while (fgets(buffer, sizeof buffer, f) != NULL)
    {
        char *div = strchr(buffer, '>');
        if (div != NULL)
        {
            *div = '\0';
            return div;
        }
    }
    return "\0";
}
char* bcv_shrx_name_cmp(char* name)
{
    puts("I give up");
    return "bye";
}
char *bcv_get_shrx_path()
{
    char* file = bcv_get_file("shrx.bvs");
    FILE* f = fopen(file, "r");
    char buffer[4100];
    while (fgets(buffer, sizeof buffer, f) != NULL)
    {
        char *div = strchr(buffer, '>');
        if (div != NULL)
        {
            char *path = div + 1;
            return path;
        }
    }
    return "\0";
}
