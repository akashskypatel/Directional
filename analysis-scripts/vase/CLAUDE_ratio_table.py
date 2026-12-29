#!/usr/bin/env python3
"""CLAUDE_ratio_table.py R2OFF_STDERR R2ON_STDERR VASE_OFF RATIO (scratch; derived numbers).
Solved side sums (R2-on, producer, SIDE_SUMS after) with preferred sums and arc chords from the R2-off run at the same
ratio. Quads per region = count0 * count1 (opposite equal), summed. Spacing = (chord sum / count) / h, h = RATIO * diag.
Chord is exact for rim arcs (kind M) and a lower bound for trace arcs (kind T)."""
import re
import sys
import numpy as np

off_lines = open(sys.argv[1], errors='replace').read().splitlines()
on_lines = open(sys.argv[2], errors='replace').read().splitlines()
tok = open(sys.argv[3]).read().split()
ratio = float(sys.argv[4])
nv = int(tok[1]); V = np.array([float(x) for x in tok[4:4 + 3 * nv]]).reshape(nv, 3)
diag = float(np.linalg.norm(V.max(axis=0) - V.min(axis=0)))
h = ratio * diag
arcs = {}
for line in off_lines:
    m = re.match(r'PROBE  arc region=(\d+) run=(\d+) arc=(\d+) kind=(\w) pref=(\S+) count=(\S+) first=(\d+):(-?\d+) second=(\d+):(-?\d+)', line)
    if m and (int(m.group(1)), int(m.group(2)), int(m.group(3))) not in arcs:
        arcs[(int(m.group(1)), int(m.group(2)), int(m.group(3)))] = (m.group(4), int(m.group(5)), int(m.group(8)), int(m.group(10)))
sums = {}
for line in on_lines:
    m = re.match(r'SIDE_SUMS stage=(\w+) region=(\d+) .*side_len_sum=([\d:,]+) agree', line)
    if m:
        sums[(m.group(1), int(m.group(2)))] = [tuple(int(x) for x in it.split(':')) for it in m.group(3).split(',')]
quads = 0; devs = []; rim_sp = []; trace_sp = []; total_dev = 0
print(f'ratio={ratio} h={h:.4f}  region counts(side0..3)  quads  side-level |count-pref| per side  spacing/h per side')
for r in range(14):
    after = sums[('after', r)]
    members = {s: [v for (rr, rn, a), v in arcs.items() if rr == r and rn == s] for s in range(4)}
    cnt = [after[s][1] for s in range(4)]
    pref = [sum(v[1] for v in members[s]) for s in range(4)]
    dev = [abs(cnt[s] - pref[s]) for s in range(4)]
    total_dev += sum(dev)
    q = cnt[0] * cnt[1] if cnt[0] == cnt[2] and cnt[1] == cnt[3] else None
    quads += q or 0
    sp = []
    for s in range(4):
        L = sum(float(np.linalg.norm(V[v[2]] - V[v[3]])) for v in members[s])
        kinds = ''.join(v[0] for v in members[s])
        val = (L / cnt[s]) / h if cnt[s] else float('nan')
        sp.append((val, kinds))
        (rim_sp if set(kinds) == {'M'} else trace_sp).append(val)
    print(f'r{r:<2} {cnt}  quads={q}  dev={dev} pref={pref}  spacing/h=' + ' '.join(f'{v:.3f}{"" if set(k) == {"M"} else "*"}' for v, k in sp))
print(f'SUMMARY total_quads(sum a*b)={quads}  side_level_dev_sum={total_dev}  rim_spacing/h range=[{min(rim_sp):.3f},{max(rim_sp):.3f}]  '
      f'trace_spacing/h (lower bound, *) range=[{min(trace_sp):.3f},{max(trace_sp):.3f}]')
