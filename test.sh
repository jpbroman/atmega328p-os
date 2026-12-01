#!/bin/sh
set -eu

mkdir -p build
"${CC:-cc}" -std=c11 -Wall -Wextra -Werror -I. tests/test_tasks.c -o build/test_tasks
./build/test_tasks
