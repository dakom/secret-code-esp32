#!/usr/bin/env bash
# Debugs the firmware running on the board: starts OpenOCD on the ESP32-S3's built-in USB JTAG,
# then GDB, which resets the chip and stops at app_main(). Quitting GDB stops OpenOCD.
#   scripts/idf.sh scripts/gdb.sh build/debug     (`task gdb` runs this; idf.sh puts both tools on PATH)
#
# This is a script, not a Taskfile command, because of Ctrl-C. In GDB, Ctrl-C pauses the chip,
# and you press it often. But Task sees every Ctrl-C too, and stops everything at the third.
# `set -m` (bash job control) runs GDB in its own process group that owns the terminal, so
# Ctrl-C reaches GDB alone. Task's built-in shell can't do this, so bash it is.
set -euo pipefail

out_dir=${1:?usage: gdb.sh <build dir, e.g. build/debug>}
gdbinit=$out_dir/gdbinit
log=$out_dir/openocd.log
[ -f "$gdbinit/gdbinit" ] || { echo "No $gdbinit/gdbinit: build first (task build MODE=...)" >&2; exit 1; }

# GDB's Python support: Espressif's xtensa-esp32s3-elf-gdb launcher runs the GDB build made for
# whichever `python3` is on PATH, and falls back to a GDB without Python (so no `freertos`
# commands) when there's no build for that version. If ESP-IDF's Python is too new, point the
# launcher at the newest installed Python that has a build, through a `python3` link in the
# build folder. ESP-IDF's packages stay importable through PYTHONPATH.
gdb_bin=$(dirname "$(command -v xtensa-esp32s3-elf-gdb)")
idf_py=$(python3 -c 'import sys; print(f"{sys.version_info[0]}.{sys.version_info[1]}")')
if [ ! -x "$gdb_bin/xtensa-esp-elf-gdb-$idf_py" ]; then
    for v in $(ls "$gdb_bin" | sed -n 's/^xtensa-esp-elf-gdb-\([0-9]*\.[0-9]*\)$/\1/p' | sort -t. -k2 -nr); do
        if py=$(PATH=/opt/homebrew/bin:/usr/local/bin:$PATH command -v "python$v"); then
            mkdir -p "$out_dir/gdb-python"
            ln -sf "$py" "$out_dir/gdb-python/python3"
            export PYTHONPATH=$(python3 -c 'import site; print(site.getsitepackages()[0])')
            export PATH=$out_dir/gdb-python:$PATH
            break
        fi
    done
fi

set -m

# OpenOCD runs in the background (its own process group too, so Ctrl-C doesn't reach it).
# Its output goes to a log, shown only if it fails to start.
openocd -f board/esp32s3-builtin.cfg > "$log" 2>&1 &
openocd_pid=$!
trap 'kill $openocd_pid 2>/dev/null; wait $openocd_pid 2>/dev/null || true' EXIT

# Wait until OpenOCD listens for GDB on port 3333
for _ in $(seq 50); do
    if ! kill -0 $openocd_pid 2>/dev/null; then
        echo "OpenOCD stopped before GDB could connect. Its log ($log):" >&2
        cat "$log" >&2
        exit 1
    fi
    nc -z 127.0.0.1 3333 2>/dev/null && break
    sleep 0.2
done

# ESP-IDF's build writes the gdbinit files: py_extensions adds FreeRTOS commands (`freertos
# task list`), gdbinit loads the ROM, bootloader and app symbols, then connects to OpenOCD,
# resets the chip, and runs to app_main(). The ESP32-S3 has 2 hardware breakpoints and
# 2 watchpoints; telling GDB so makes it refuse a third instead of failing on the chip.
# GDB's own exit status is the script's (e.g. after `quit` or a failed batch command).
xtensa-esp32s3-elf-gdb -q \
    -ex 'set remote hardware-breakpoint-limit 2' \
    -ex 'set remote hardware-watchpoint-limit 2' \
    -x "$gdbinit/py_extensions" \
    -x "$gdbinit/gdbinit" \
    "${@:2}"
