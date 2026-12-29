#!/usr/bin/env python3
"""CLAUDE_balance_analysis.py PROBE_STDERR VASE_OFF (scratch). Reads the PROBE lines of one probe run (arc lines,
run lines, balance receipts) and the source vertex positions from vase.off. Prints per region: its four sides in walk
order (arc count, kind letters, preferred and balanced counts, chord length, count, length/count ratio), whether
opposite sides are equal, and which arcs are trace arcs shared with other regions. Chord length = |V[a]-V[b]| of an
arc's end vertices: exact for a single-edge rail arc, a lower bound for a trace arc. Derived numbers, not measured."""
import collections
import re
import sys
import numpy as np

lines = open(sys.argv[1], errors='replace').read().splitlines()
tok = open(sys.argv[2]).read().split()
nv, nf = int(tok[1]), int(tok[2])
V = np.array([float(x) for x in tok[4:4 + 3 * nv]]).reshape(nv, 3)

arcs = {}  # (region, run, arc) -> dict, first pass only
run_rows = {}
balances = []
for line in lines:
    m = re.match(r'PROBE  arc region=(\d+) run=(\d+) arc=(\d+) kind=(\w) pref=(\S+) count=(\S+) first=(\d+):(-?\d+) second=(\d+):(-?\d+)', line)
    if m:
        key = (int(m.group(1)), int(m.group(2)), int(m.group(3)))
        if key not in arcs:
            arcs[key] = dict(kind=m.group(4), pref=int(m.group(5)), count=int(m.group(6)),
                             va=int(m.group(8)), vb=int(m.group(10)))
        continue
    m = re.match(r'PROBE  run side=(\d+) first=(\d+) len=(\d+) before=(\S+) after=(\S+)', line)
    if m:
        continue
    if line.startswith('PROBE balance'):
        balances.append(line)
    m = re.match(r'PROBE region=(\d+) corners=(\d+) turning=(-?\d+) refusals=(\d+) four_sided=(\d)', line)
    if m:
        run_rows.setdefault('region', {})[int(m.group(1))] = (int(m.group(2)), int(m.group(3)), int(m.group(4)), int(m.group(5)))

uses = collections.Counter()
regions = sorted({k[0] for k in arcs})
for (r, run, a), d in arcs.items():
    uses[a] += 1
print('BALANCE', *sorted(set(balances)), sep='\n  ')
for r in regions:
    sides = sorted({(run) for (rr, run, a) in arcs if rr == r})
    report = []
    counts = []
    for run in sides:
        members = [(a, d) for (rr, rn, a), d in arcs.items() if rr == r and rn == run]
        count = sum(d['count'] for _, d in members)
        pref = sum(d['pref'] for _, d in members)
        length = sum(float(np.linalg.norm(V[d['va']] - V[d['vb']])) for _, d in members if d['va'] >= 0 and d['vb'] >= 0)
        kinds = ''.join(d['kind'] for _, d in members)
        shared = sum(1 for a, d in members if d['kind'] == 'T')
        counts.append(count)
        ratio = length / count if count else float('nan')
        report.append(f'side{run}: arcs={len(members)} kinds={kinds} pref={pref} count={count} len={length:.4f} len/count={ratio:.4f} trace_arcs={shared}')
    eq = len(counts) == 4 and counts[0] == counts[2] and counts[1] == counts[3]
    print(f'REGION r{r} opposite_equal={int(eq)} counts={counts}')
    for line in report:
        print('  ' + line)
trace_arcs = [a for a in uses if any(d['kind'] == 'T' for (rr, rn, aa), d in arcs.items() if aa == a)]
print('SUMMARY regions_with_arcs', len(regions), 'arc_uses_by_kind', dict(collections.Counter(d['kind'] for d in arcs.values())))
print('SUMMARY trace_arcs_used_by_two_regions', sum(1 for a in trace_arcs if uses[a] == 2), 'of', len(trace_arcs))
