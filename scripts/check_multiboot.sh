#!/bin/sh
# SPDX-License-Identifier: MIT
set -eu
ELF="${1:-bin/kernel-cthulhu.elf}"
if [ ! -f "$ELF" ]; then
    echo "missing $ELF" >&2
    exit 1
fi
if ! readelf -S "$ELF" | grep -q '\.multiboot'; then
    echo "no .multiboot section" >&2
    exit 1
fi
OFFSET=$(readelf -SW "$ELF" | awk '$3 == ".multiboot" { print $6 }')
if [ -z "$OFFSET" ]; then
    echo "could not determine multiboot offset" >&2
    exit 1
fi
VALUE=$((0x$OFFSET))
if [ "$VALUE" -ge 8192 ]; then
    echo "multiboot header at $OFFSET, outside the first 8 KiB" >&2
    exit 1
fi
echo "multiboot header offset: $OFFSET"
