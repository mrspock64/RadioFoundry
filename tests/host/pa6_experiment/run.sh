#!/bin/sh
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Lars-Erik Karlsson
set -eu
here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
src="${1:?Usage: run.sh /path/to/patched/RadioFoundry}"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
for mode in 0 1 2; do
  "${CC:-cc}" -std=c11 -Wall -Wextra -Werror -Wundef \
    -DRFOUNDRY_POWER_10W=1 -DUVF_KEYPAD_TEST="$mode" \
    -I"$here" -I"$src/platform/stm32f4/fsmc_keypad" \
    "$src/platform/stm32f4/fsmc_keypad/fsmc_keypad.c" "$here/test.c" -o "$tmp/test"
  "$tmp/test"
done
