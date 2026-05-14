# Copyright 2026 Michael Hope <michaelh@juju.nz>
# SPDX-License-Identifier: MIT

import serial
import pexpect.fdpexpect
import sys
import time

BENCHMARK4 = """
300 PRINT"S"
400 K=0
500 K=K+1
510 LET A=K/2*3+4-5
600 IF K<1000 THEN 500
700 PRINT"E"
800 END
"""


def send(reader, msg):
    chunk = 7
    for i in range(0, len(msg), chunk):
        reader.send(msg[i : i + chunk])
        time.sleep(0.01)


def main():
    ser = serial.Serial("/dev/ttyACM0", 500000)
    reader = pexpect.fdpexpect.fdspawn(ser, timeout=10)
    # reader.logfile = sys.stdout.buffer
    reader.send("1\n")
    reader.expect("0001")

    reader.send("E000R\n")
    reader.expect(">")
    for line in BENCHMARK4.split("\n"):
        send(reader, line + "\n")
        reader.expect(">")

    reader.send("RUN\n")
    reader.expect("S")
    start = time.time()
    reader.expect("E")
    took = time.time() - start
    print(f"\ntook {took:.3f}")
    reader.expect(">")


if __name__ == "__main__":
    main()
