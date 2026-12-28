// #include "builtins/builtins.h"
// #include "compat.h"
// #include "flag_util.h"
// #include <unistd.h>
//
// bool
// cmd_ext(int argc, char * argv[])
// {
//     bool flag_local = has_flag(argc, argv, "+local");
//     char* template = flag_local ? "/usr/local/bin/%s" : "/usr/bin/%s";
//     char* name = argv[check_flags_present(argc, argv) + 1];
//     char buffer[64];
//     COMPAT_SNPRINTF(buffer, sizeof buffer, template, name);
//     execvp(buffer, argv);
//     return true;
// }

/*
 * exec +local program
 *  0      1     2
 * flags = 1
 * flags+1 = 2 :check:
 *
 * exec program
 * flags = 0
 * +1 = 1 :check:
 */
