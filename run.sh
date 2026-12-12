#!/bin/sh
# Run the supplied Raspberry Pi 3B image with QEMU.
set -eu
LAB4_ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
exec qemu-system-aarch64 -M raspi3b -kernel "$LAB4_ROOT/kernel8.img" -serial null "$@"
