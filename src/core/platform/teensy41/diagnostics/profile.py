#!/usr/bin/env python3
"""Turns the output of teensy41::diagnostics::profile() into time per function.

    profile.py <elf> < console-output.txt

The elf must be the very build that was running.
"""
import bisect
import collections
import re
import subprocess
import sys

symbols = []
for line in subprocess.run(["arm-none-eabi-nm", "-C", sys.argv[1]], capture_output=True, text=True, check=True).stdout.splitlines():
    match = re.match(r"([0-9a-f]{8}) [tTwW] (.*)", line)
    if match:
        symbols.append((int(match[1], 16), match[2]))
symbols.sort()
starts = [address for address, _ in symbols]

text = sys.stdin.read()
header = re.search(r"PROFILE samples (\d+) interrupts (\d+) elsewhere (\d+)", text)
if not header:
    sys.exit("no profile found")
samples, interrupts, elsewhere = map(int, header.groups())
times = collections.Counter()
for address, count in re.findall(r"\b([0-9a-f]+):(\d+)", text[header.end():]):
    # A bucket is 64 bytes, so may straddle functions: go by its middle. Small ones get confused
    # with their neighbours.
    index = bisect.bisect_right(starts, int(address, 16) + 32) - 1
    times[symbols[index][1]] += int(count)
print(f"{samples} samples, {100 * interrupts / samples:.1f}% in interrupts, {100 * elsewhere / samples:.1f}% in unknown code")
for name, count in times.most_common(40):
    print(f"{100 * count / samples:5.1f}%  {name[:110]}")
print(f"{100 * (samples - elsewhere - sum(times.values())) / samples:5.1f}%  (too little to be listed)")
