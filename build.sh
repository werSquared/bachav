#!/usr/bin/env bash

shopt -s globstar nullglob

BUILD="build"
SRC="src"
INCLUDE="include"

sources=(src/**/*.c)
TARGET="$BUILD/bachav"
CFLAGS="-std=gnu2x"
CC="cc"

mkdir -p $BUILD
$CC "${CFLAGS[@]}" -o "$TARGET" "-I${INCLUDE[@]}" "${sources[@]}"
