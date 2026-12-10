#!/usr/bin/env bash
# Runs one command with ESP-IDF's tools (idf.py, the ESP32 compiler, esptool, QEMU) on PATH:
#   scripts/idf.sh idf.py build
# ESP-IDF's export.sh only works in bash or zsh, not in Task's built-in shell, so the
# Taskfile goes through this. Nothing changes in the shell you ran `task` from.
set -e
: "${IDF_PATH:?IDF_PATH is not set}"
# export.sh reports its progress on every run: keep it, and show it only if loading fails
log=$(mktemp)
trap 'rm -f "$log"' EXIT
if ! . "$IDF_PATH/export.sh" > "$log" 2>&1; then
    cat "$log" >&2
    exit 1
fi
rm -f "$log"
trap - EXIT
exec "$@"
