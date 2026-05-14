# ch65

`ch65` is a 65C02 emulator and Apple 1 system simulation. It can run wozmon,
a1basic, and achieves the equivalent of a 1.8 MHz 6502 when running on the
CH32V006.

The core emulator is generated which makes it straight forward to experiment
with switch based, threaded, or tail call based architectures.

## Building

See .forgejo/workflows/build.yaml. `ch65` builds for Linux and Zephyr and
requires the cc65 toolchain.
