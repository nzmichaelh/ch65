# Copyright 2026 Michael Hope <michaelh@juju.nz>
# SPDX-License-Identifier: MIT

with open("a1basic.bin", "rb") as a1:
    with open("wozmon.bin", "rb") as wozmon:
        with open("rom.bin", "wb") as out:
            out.write(a1.read())
            out.write(b"\0" * (4096 - 256))
            out.write(wozmon.read())
