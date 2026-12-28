#include "compat.h"
#include "helpers/bcv.h"
//#include "helpers/shrx.h"
#include <stddef.h>
#include <stdio.h>

bool
shrx_get(/*const*/ char *name, char *out, size_t out_size)
{
    // finds the file in the special folder
    char *file = bcv_get_file("shrx.bvs");
    compat_file_t f = fopen(file, "r");
    char buffer[4100];
    bool found = false;
    while (compat_fgets(buffer, sizeof buffer, f) != NULL)
    {
        buffer[strcspn(buffer, "\r\n")] = '\0'; // remove newline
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

bool
shrx_replace(char *arg, char *out, size_t out_size)
{
    int success;
    if (arg[0] != '\\')
        success = snprintf(out, out_size, "%s", arg);
    else
    {
        const char *name_start = arg+1;
        const char *rest = strchr(name_start, '/');
        if (rest == NULL)
            rest = arg + strlen(arg);
        char name[256];
        size_t name_len = rest - name_start;
        if (name_len >= sizeof name)
            return false;
        memcpy(name, name_start, name_len);
        name[name_len] = '\0';

        char dir[4096];

        if (!shrx_get(name, dir, sizeof dir))
            return false;

        success = snprintf(out, out_size, "%s%s", dir, rest);
    }
    return true;
}
