#!/usr/bin/env python3
# CLAUDE_thin_end_table.py RUNDIR FAILING_REGIONS... (scratch, round 17). For each four-sided region of a diagnostic run:
# the end sides (0 and 2) and long sides (1 and 3): length per division, and the ratio of the long side's per-division
# length to the shorter end's per-division length. Marks regions with a failing quad (from the diagnostic report).
import os
import re
import subprocess
import sys

rundir = sys.argv[1]
failing = {int(x) for x in sys.argv[2:]}
here = os.path.dirname(os.path.abspath(__file__))
txt = subprocess.run([sys.executable, "-I", os.path.join(here, "CLAUDE_side_lengths2.py"), rundir],
                     capture_output=True, text=True).stdout.splitlines()
rows = {}
cur = None
for ln in txt:
    m = re.match(r"\s*(\d+)\s+([0-3])\s+(\d+)\s+(\S+)\s+(\S+)$", ln)
    if m:
        r, s, c, L = int(m.group(1)), int(m.group(2)), int(m.group(3)), float(m.group(4))
        rows.setdefault(r, {})[s] = (c, L)
print("CLAUDE_THIN run=%s" % os.path.basename(rundir))
print("region  failing  end0(div,len,per)   end2(div,len,per)   long1(div,len,per)   long3(div,len,per)   long/end per-division ratio")
for r in sorted(rows):
    s = rows[r]
    if len(s) < 4:
        continue
    def per(k):
        c, L = s[k]
        return L / c if c else 0.0
    ends = [per(0), per(2)]
    longs = [per(1), per(3)]
    emin = min(ends) if min(ends) > 0 else 1e-9
    ratio = max(longs) / emin
    print("%6d  %7s  %2d %.4f %.5f  %2d %.4f %.5f  %2d %.4f %.5f  %2d %.4f %.5f   %10.1f" % (
        r, "FAIL" if r in failing else "-", s[0][0], s[0][1], per(0), s[2][0], s[2][1], per(2),
        s[1][0], s[1][1], per(1), s[3][0], s[3][1], per(3), ratio))
