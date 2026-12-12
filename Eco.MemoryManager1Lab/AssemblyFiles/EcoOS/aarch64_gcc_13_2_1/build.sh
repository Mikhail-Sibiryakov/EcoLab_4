#!/bin/sh
set -eu
LAB4_ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/../../../.." && pwd)
exec "$LAB4_ROOT/build.sh" build
