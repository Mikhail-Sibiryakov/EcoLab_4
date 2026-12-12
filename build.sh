#!/bin/sh
# Build the supplied Eco projects with the locally installed AArch64 tools.
set -eu
LAB4_ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
LAB4_MATERIALS="$LAB4_ROOT/../Materials"
ECO_FRAMEWORK=${ECO_FRAMEWORK:-"$LAB4_MATERIALS/lab4/Eco.Framework_20261201"}
ECO_TOOLCHAIN=${ECO_TOOLCHAIN:-"$LAB4_MATERIALS/lab4/eco-aarch64-none-elf-gcc-13.2.0-linux-x86_64"}
LAB4_GCC="$ECO_TOOLCHAIN/bin/aarch64-none-elf-gcc"
if [ ! -x "$LAB4_GCC" ]; then
    LAB4_GCC="$ECO_TOOLCHAIN/bin/aarch64-none-elf-gcc-13.2.0"
fi
LAB4_BINUTILS="$ECO_TOOLCHAIN/aarch64-none-elf/bin"
if [ ! -x "$LAB4_BINUTILS/as" ]; then
    LAB4_BINUTILS="$LAB4_MATERIALS/eco-aarch64-none-elf-gcc-13.2.0-linux-x86_64/aarch64-none-elf/bin"
fi
LAB4_BINUTILS=${ECO_BINUTILS:-"$LAB4_BINUTILS"}
export ECO_FRAMEWORK ECO_TOOLCHAIN
LAB4_OUT="$LAB4_ROOT/BuildFiles/EcoOS/arm64-v8a/StaticRelease"
case "${1:-build}" in
    run)
        exec "$LAB4_ROOT/run.sh"
        ;;
    build|clean)
        LAB4_ACTION=all
        if [ "${1:-build}" = clean ]; then LAB4_ACTION=clean; fi
        for LAB4_PROJECT in Eco.MemoryManager1Lab MySimpleEcoOS; do
            make --no-print-directory -C "$LAB4_ROOT/$LAB4_PROJECT/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1" \
                "$LAB4_ACTION" CC="$LAB4_GCC -B$LAB4_BINUTILS/" AR="$LAB4_BINUTILS/ar" OBJCOPY="$LAB4_BINUTILS/objcopy"
        done
        if [ "$LAB4_ACTION" = all ]; then
            cp "$LAB4_OUT/kernel8.img" "$LAB4_ROOT/kernel8.img"
        fi
        ;;
    *)
        echo 'Usage: ./build.sh [build|run|clean]' >&2
        exit 2
        ;;
esac
