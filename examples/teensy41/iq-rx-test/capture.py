#!/usr/bin/env python3
"""Records I/Q and audio from the running iq-rx-test and saves them.

    capture.py [name] [keys] [port]

First sends any keys (e.g. s for the synthetic signal). Writes <name>-iq.wav (I left, Q
right) and <name>-audio.wav (24 kHz). Close any terminal program on the port first.
"""
import base64
import os
import re
import sys
import termios
import time
import tty
import wave

name = sys.argv[1] if len(sys.argv) > 1 else "capture"
keys = sys.argv[2] if len(sys.argv) > 2 else ""
port = sys.argv[3] if len(sys.argv) > 3 else "/dev/ttyUSB0"

fd = os.open(port, os.O_RDWR | os.O_NOCTTY)
tty.setraw(fd)
attributes = termios.tcgetattr(fd)
attributes[4] = attributes[5] = termios.B115200
attributes[6][termios.VMIN], attributes[6][termios.VTIME] = 0, 10
termios.tcsetattr(fd, termios.TCSAFLUSH, attributes)

for key in keys:
    os.write(fd, key.encode())
    time.sleep(0.5)
if keys:
    time.sleep(3)  # for the AGC to settle
os.write(fd, b"r")

block, data, buffer, saved, deadline = None, "", b"", 0, time.time() + 150
while saved < 2 and time.time() < deadline:
    buffer += os.read(fd, 4096)
    *lines, buffer = buffer.split(b"\n")
    for line in (l.decode(errors="replace").strip() for l in lines):
        begin = re.search(r"BEGIN (\w+) (\d+) (\d+)$", line)  # perhaps after some leftover output
        if begin:
            block, size, rate = begin.groups()
            data = ""
            print(f"receiving {block}, {size} bytes")
        elif line.startswith("END ") and block:
            samples = base64.b64decode(data)[: int(size)]
            if len(samples) != int(size):
                print(f"WARNING: {block}: got {len(samples)} of {size} bytes")
            with wave.open(f"{name}-{block}.wav", "wb") as out:
                out.setnchannels(2 if block == "iq" else 1)
                out.setsampwidth(2)
                out.setframerate(int(rate))
                out.writeframes(samples)
            print(f"wrote {name}-{block}.wav")
            block, saved = None, saved + 1
        elif block:
            data += line
        elif line:
            print(line)
if saved < 2:
    sys.exit("timed out with something missing: is the test running, and the port free?")
