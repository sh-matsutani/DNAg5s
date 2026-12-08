#!/bin/sh
# connect.sh : connect source files into one text for printing.
#   connect.sh file1 file2 ...  > dir.src
# Each file begins on a new page (form feed) with its name.
first=1
for f in "$@"; do
    if [ $first -eq 0 ]; then printf '\f'; fi
    first=0
    printf '%s\n' "========================================"
    printf '%s\n' " $f"
    printf '%s\n' "========================================"
    tr -d '\r' < "$f" | expand -t 8
done
