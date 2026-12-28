#pragma once

#include <stddef.h>

typedef bool (*cmd_executor)(int argc, char* argv[]);
struct builtin_command {
  const char* name;
  cmd_executor func;
  const char* help;
};

bool cmd_create_file(int argc, char* argv[]);
bool cmd_show_dir(int argc, char* argv[]);
bool cmd_create_dir(int argc, char* argv[]);
bool cmd_delete(int argc, char*argv[]);
bool cmd_peek(int argc, char* argv[]);
bool cmd_new_chdir(int argc, char* argv[]);
bool cmd_list_commands(int argc, char* argv[]);

/*
 * bool cmd_create_shortcut(int argc, char* argv[]);
 * const char* help_shortcut[] =
 * {
 *     "shortcut: creates new shortcuts for directories",
 *     "  set\t  creates a new shortcut",
 *     "    syntax: shortcut set <shortcut_name> <absolute_path>",
 *     "  list\t lists existing shortcuts",
 *     NULL
 * };
*/
bool cmd_close(int argc, char* argv[]);
bool cmd_version(int argc, char* argv[]);
bool cmd_wipe(int argc, char* argv[]);
bool cmd_chdir(int argc, char* argv[]);
static const struct builtin_command builtin_commands[] = {
    {"peek",     cmd_peek,              "shows contents of a directory\nsyntax: peek [flag] [dir]\n  +long\t Shows one item per line\n  +dir\t  only shows directories\n  +file\t only shows files\n  +less\t hides dot-prefixed folders (e.g., ~/.bcv)\n"},
    {"gt",       cmd_chdir,             "changes current working directory\nsyntax: gt <target>\n"},
    {"del",      cmd_delete,            "deletes a file or folder\nsyntax: del [flags] <target>\n  +dir\t deletes a directory (empty or not)\n"},
    {"version",  cmd_version,           "displays current Bachav version\n"},
    {"nd",       cmd_create_dir,        "creates a new directory\nsyntax: nd target\n  +dir\t deletes a directory (empty or not)\n"},
    {"gtn",      cmd_new_chdir,         "creates a new directory and changes current working directory\nsyntax: gtn <dir>\n"},
    {"nf",       cmd_create_file,       "creates a new file\nsyntax: nf <file_path>\n"},
    {"prtd",     cmd_show_dir,          "prints current working directory\n"},
    {"wipe",     cmd_wipe,              "cleans the terminal\n"},
    {"help",     cmd_list_commands,     "a list of all current commands"},
    {"quit",     cmd_close,             "exits the terminal"},
    //{"shortcut", cmd_create_shortcut,   "Creates a shortcut for a directory"}
};

static constexpr size_t builtin_commands_length = sizeof builtin_commands / sizeof *builtin_commands;
