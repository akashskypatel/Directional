#!/usr/bin/env python3
"""CLAUDE_side_table.py R2OFF_STDERR R2ON_STDERR VASE_OFF (scratch, derived numbers only).
Side counts before and after the solve come from the R2-on run's SIDE_SUMS lines (producer, corner sides).
Preferred counts and arc endpoints come from the R2-off structure run's PROBE arc lines (same topology, the probe's own
run order, checked against SIDE_SUMS span counts). Chord length = |V[a]-V[b]| in vase.off units: exact for a
single-edge rim arc, a LOWER bound for a trace arc (a trace arc whose ends share a vertex has chord 0 and no bound)."""
import re
import sys
import numpy as np

arc_lines, side_lines = open(sys.argv[1], errors='replace').read().splitlines(), open(sys.argv[2], errors='replace').read().splitlines()
tok = open(sys.argv[3]).read().split()
nv = int(tok[1])
V = np.array([float(x) for x in tok[4:4 + 3 * nv]]).reshape(nv, 3)

arcs = {}
for line in arc_lines:
    m = re.match(r'PROBE  arc region=(\d+) run=(\d+) arc=(\d+) kind=(\w) pref=(\S+) count=(\S+) first=(\d+):(-?\d+) second=(\d+):(-?\d+)', line)
    if m and (int(m.group(1)), int(m.group(2)), int(m.group(3))) not in arcs:
        arcs[(int(m.group(1)), int(m.group(2)), int(m.group(3)))] = (m.group(4), int(m.group(5)), int(m.group(8)), int(m.group(10)))

sums = {}
for line in side_lines:
    m = re.match(r'SIDE_SUMS stage=(\w+) region=(\d+) .*side_len_sum=([\d:,]+) agree', line)
    if m:
        sums[(m.group(1), int(m.group(2)))] = [tuple(int(x) for x in item.split(':')) for item in m.group(3).split(',')]

print('region side kinds arcs pref before count after dev_before dev_after chord_sum len_per_count(chord) exact')
for r in range(14):
    if ('after', r) not in sums:
        print(f'r{r} no side sums'); continue
    after, before = sums[('after', r)], sums[('before', r)]
    pair_ok = after[0][1] == after[2][1] and after[1][1] == after[3][1]
    for s in range(4):
        members = [v for (rr, rn, a), v in arcs.items() if rr == r and rn == s]
        spans, count_after = after[s]
        assert len(members) == spans, (r, s, len(members), spans)
        pref = sum(v[1] for v in members)
        count_before = before[s][1]
        chord = sum(float(np.linalg.norm(V[v[2]] - V[v[3]])) for v in members)
        kinds = ''.join(v[0] for v in members)
        exact = 'exact' if set(kinds) == {'M'} else 'lower-bound'
        ratio = chord / count_after if count_after else float('nan')
        print(f'r{r} s{s} {kinds} arcs={spans} pref={pref} before={count_before} after={count_after} '
              f'dev_before={abs(count_before - pref)} dev_after={abs(count_after - pref)} chord={chord:.4f} '
              f'chord/count={ratio:.4f} {exact}  pairs_equal_after={int(pair_ok)}')
