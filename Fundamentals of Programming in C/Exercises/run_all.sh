#!/bin/bash
# Compiles and runs the C exercises with sanitizers and writes c_runlog.txt
# Usage (Linux, macOS or WSL):  bash run_all.sh
FLAGS="-Wall -Wextra -std=c11 -g -fsanitize=address,undefined"
OUT=c_runlog.txt
: > "$OUT"
for f in 01_pointers 02_dynamic_memory 03_file_handling 04_bug_hunt; do
  {
    echo "=================================================="
    echo "\$ gcc $FLAGS $f.c -o $f"
    gcc $FLAGS $f.c -o $f 2>&1
    echo "(compile exit code: $?)"
    echo "\$ ./$f"
    ./$f 2>&1
    echo "(exit code: $?)"
    echo
  } >> "$OUT"
done