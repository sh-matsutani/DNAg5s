#!/bin/bash

if [ $# -eq 0 ]; then
    echo "error"
    exit 1
fi

for file in "$@"; do
    if [ -f "$file" ]; then
        sed -i -E 's/^([[:space:]]*string[[:space:]]+header[[:space:]]*=[[:space:]]*)ON;/\1OFF/' "$file"
        echo "OK: $file"
    else
        echo "Not find it: $file"
    fi
done
