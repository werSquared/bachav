#include "compat.h"
#include "builtins/builtins.h""
/*
 * Note:
 * Please do NOT delete the debug prints
 * They're kinda important
 * and I'm too lazy to put them back if you delte them
 * just leave them tere they're not bothering anyone
 * -- wer
 */

char
*bcv_get_dir()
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
    int n = COMPAT_SNPRINTF(path, sizeof path, "%s/.bcv", home);
    if (n < 0 || (size_t)n >= sizeof path)
    {
        COMPAT_FPRINT(stderr, "Error: path too long.\n");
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
bool
bcv_exists()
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
char
*bcv_get_file(char* file)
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

bool bcv_get_shrx(const char *name, char *out, size_t out_size)
{
    char *file = bcv_get_file("shrx.bvs");
    compat_file_t f = fopen(file, "r");
    char buffer[4100];
    bool found = false;
    while (compat_fgets(buffer, sizeof buffer, f) != NULL)
    {
        buffer[strcspn(buffer, "\r\n")] = '\0'; // remove new line
        char *separator = strchr(buffer, '>');
        if (separator == NULL)
            continue;
        *separator = '\0';
        char *path = separator+1;
        if (strcmp(buffer, name) == 0)
        {
            COMPAT_SNPRINTF(out, out_size, "%s", path);
            found = true;
        }
    }
    COMPAT_CLOSE(f);
    return found;
}
