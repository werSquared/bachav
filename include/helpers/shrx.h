#pragma once

#include <stddef.h>

bool
shrx_get(/*const*/ char *name, char *out, size_t out_size);

bool
shrx_replace(char *arg, char *out, size_t out_size);
