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
bool cmd_chdir(int argc, char* argv[]);
bool cmd_new_chdir(int argc, char* argv[]);
bool cmd_list_commands(int argc, char* argv[]);
bool cmd_create_shortcut(int argc, char* argv[]);
bool cmd_close(int argc, char* argv[]);
bool cmd_version(int argc, char* argv[]);
bool cmd_wipe(int argc, char* argv[]);

static const struct builtin_command builtin_commands[] = {
    {"version",  cmd_version,           "Displays current Bachav version"},
    {"nd",     cmd_create_dir,        "Creates a new directory"},
    {"ncd",     cmd_new_chdir,         "Creates a new directory and makes it your new working directory"},
    {"del",      cmd_delete,            "Deletes a file"},
    {"nf",    cmd_create_file,       "Makes a new file"},
    {"cd",     cmd_chdir,             "Changes your current working directory"},
    {"curr",  cmd_show_dir,          "Prints current working directory"},
    {"peek",     cmd_peek,              "Lists directory contents"},
    //{"wipe",     cmd_wipe,              "Wipes the terminal"},
    {"?",   cmd_list_commands,     "Prints a list of all current commands"},
    {"quit",    cmd_close,             "Closes the terminal"},
    {"shortcut", cmd_create_shortcut,   "Creates a shortcut for a directory"}
};

static constexpr size_t builtin_commands_length = sizeof builtin_commands / sizeof *builtin_commands;
