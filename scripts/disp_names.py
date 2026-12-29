#!/usr/bin/env python3
"""The log's "marioStDisp by function: distance:us ..." with the functions' names.
disp_names.py <the program's ELF, b-gx/ttyd-eu> <ttyd.log>"""
import bisect, re, subprocess, sys

names = subprocess.run(["nm", "--defined-only", sys.argv[1]], capture_output=True, text=True).stdout
table = sorted((int(l.split()[0], 16) & ~1, l.split()[2]) for l in names.splitlines() if len(l.split()) == 3 and l.split()[1] in "tT")
start = [a for a, _ in table]
base = next(a for a, n in table if n == "portVitaTimes")
for line in open(sys.argv[2], errors="replace"):
    if "by function:" in line:
        out = []
        for far, us in re.findall(r"(-?\d+):(\d+)", line.split("by function:")[1]):
            at = base + int(far)
            out.append(("(none)" if far == "0" else table[bisect.bisect(start, at & ~1) - 1][1]) + " " + us)
        print(("  LATE FRAMES " + line.split("frames,")[0].split()[1] + ": " if "late frames" in line else "") + ", ".join(out))
    elif "map '" in line:
        print(line.strip()[:120])
