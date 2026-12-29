<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 Lars-Erik Karlsson -->

# MD-UV390 Plus 10 W PA6 bench experiment (unofficial fork)

Baseline: ae342848 (the reported December 19, 2026 build).
Reported symptom: 1–6, 0 and * do not register, including in Diagnostics.
These keys are all on PA6 in the matrix in [hardware-mduv380.md](../spec/hardware-mduv380.md).
No root cause has been established. The owner previously used OpenGD77 successfully.
This experimental fork was prepared after a comparison of the two firmware implementations;
no foreign source text was copied, but this work is not represented as a clean-room
upstream contribution. Review provenance and the project's contribution requirements
before any upstream submission.

The test options are disabled by default, and electrical experiments are limited to
row 0 on the 10 W build. No change to power tables, clocks, flash layout or AMBE codec.

## Build

Use the repository's [toolchain and build instructions](../dev/building.md).
From the repository root:

```sh
git submodule update --init
sh tests/host/pa6_experiment/run.sh "$PWD"
for mode in 0 1 2; do
  make BOARD=mduv380 POWER=10w CONFIG_DIAG=y \
    BUILD="build/pa6-test-$mode" \
    MDUV380_DEFS="-DUVF_KEYPAD_DIAG=1 -DUVF_KEYPAD_TEST=$mode" || exit 1
done
```

| Mode | Purpose |
|---|---|
| 0 | Existing scan logic with raw row snapshot enabled |
| 1 | Set PA6 output type explicitly to push-pull and speed to low on every scan |
| 2 | Increase PA6 settling time from 5 to 30 microseconds |

All three variants retain the existing row polarity, inactive pulls, column bus handling
and discharge timing for controlled comparisons. The full ARM builds and on-radio
checks are pending. Host mocks verify the code sequence, not real electrical behavior.

## Bench checks

Back up firmware, codec, codeplug, settings and calibration before installing anything.
Use the official [installation instructions](../user/02-installing.md) and verify the
10 W build and the recovery route. Do not write a raw image with an unrelated flasher.
Tests need no RF transmission.

Open Diagnostics and find the line containing A6, D2 and D3.
Alternatively use the wired debug link with `python3 tools/rfoundry_debug.py diag --watch 0.5 --raw`.
Hold one key at a time for at least a second. Expected hexadecimal A6 values:

| Key | A6 |
|---|---|
| none | 00 |
| 1 | 01 |
| 2 | 02 |
| 3 | 04 |
| 4 | 08 |
| 5 | 10 |
| 6 | 20 |
| 0 | 40 |
| * | 80 |

Use 7 (D2=08) as a control, then test the other keys, encoder and display.
Watch for ghost keys. Record results for each build independently. An all-zero A6
result is not proof of a physical fault; a repeat with the previously functioning
firmware can help distinguish causes. No firmware has yet been flashed as part of
this experiment.
