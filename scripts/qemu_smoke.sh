#!/bin/sh
# SPDX-License-Identifier: MIT
set -eu
ELF="${1:-bin/kernel-cthulhu.elf}"
OUTPUT=$(mktemp)
trap 'rm -f "$OUTPUT"' EXIT
if ! command -v qemu-system-x86_64 >/dev/null 2>&1; then
    echo "qemu-system-x86_64 is required" >&2
    exit 1
fi
set +e
timeout 8 qemu-system-x86_64 -kernel "$ELF" -display none -no-reboot \
    -serial "file:$OUTPUT"
set -e
cat "$OUTPUT"
if ! grep -q "kernel ready" "$OUTPUT"; then
    echo "kernel did not reach the shell banner" >&2
    exit 1
fi
echo "smoke test passed"
