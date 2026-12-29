#!/usr/bin/env python3
"""CLAUDE_probe_summary.py PROBE_STDERR (scratch). Reads the PROBE lines of one probe run and prints, per region,
the corners, turning, refusals and four-sided flag, the side sums before and after the balance, the balance
receipts, the loop count, and the derived quad expectation. Derived, not measured: quads = sum over four-sided
regions of (run0 after) x (run1 after), counted only when opposite runs are equal after the balance."""
import re
import sys

lines = open(sys.argv[1], errors='replace').read().splitlines()
probe = [l for l in lines if l.startswith('PROBE')]
print(f'PROBE_LINES {len(probe)}')
for l in probe:
    if l.startswith('PROBE once_used') or l.startswith('PROBE balance') or l.startswith('PROBE schedule') or l.startswith('PROBE network'):
        print(l[:240])
regions = {}
runs = {}
for l in probe:
    m = re.match(r'PROBE region=(\d+) corners=(\d+) turning=(-?\d+) refusals=(\d+) four_sided=(\d)', l)
    if m:
        regions[int(m.group(1))] = dict(corners=int(m.group(2)), turning=int(m.group(3)),
                                        refusals=int(m.group(4)), four=int(m.group(5)))
    m = re.match(r'PROBE region=(\d+) sides=(\d+) bound=(\d) arcs=(\S+) rails=(\S+) interior_singularity_free=(\d)', l)
    if m:
        regions.setdefault(int(m.group(1)), {}).update(sides=int(m.group(2)), bound=int(m.group(3)),
                                                       arcs=m.group(4), rails=m.group(5), isf=int(m.group(6)))
    m = re.match(r'PROBE  run side=(\d+) first=(\d+) len=(\d+) before=(\S+) after=(\S+)', l)
    if m:
        r = None
    m2 = re.match(r'PROBE  node side=(\d+) node=(\d+) vertex=(-?\d+) singular=(\d) in=(\S+) out=(\S+) ports=(\d+) .* gap=(-?\d+) rule=(\S+)', l)
    if m2:
        runs.setdefault('nodes', []).append(m2.groups())
current = None
run_rows = {}
for l in probe:
    m = re.match(r'PROBE region=(\d+) sides=', l)
    if m:
        current = int(m.group(1))
    m = re.match(r'PROBE  run side=(\d+) first=(\d+) len=(\d+) before=(\S+) after=(\S+)', l)
    if m and current is not None:
        run_rows.setdefault(current, []).append((int(m.group(1)), int(m.group(3)), int(m.group(4)) if m.group(4).isdigit() else m.group(4), m.group(5)))
expect = 0
exact = True
print('REGION corners turning refusals four_sided arcs rails isf | runs(side len before after)')
for r in sorted(regions):
    d = regions[r]
    rr = run_rows.get(r, [])
    print(f"r{r} corners={d.get('corners')} turning={d.get('turning')} refusals={d.get('refusals')} "
          f"four={d.get('four')} arcs={d.get('arcs')} rails={d.get('rails')} isf={d.get('isf')} | "
          + ' '.join(f"[{s} {n} {b} {a}]" for s, n, b, a in rr))
    if d.get('four') == 1 and len(rr) == 4:
        after = [int(a) for _, _, _, a in rr]
        if after[0] == after[2] and after[1] == after[3]:
            expect += after[0] * after[1]
        else:
            exact = False
            print(f"  r{r}: opposite runs unequal after balance: {after}")
four_count = sum(1 for r in regions.values() if r.get('four') == 1)
print(f'SUMMARY regions={len(regions)} four_sided={four_count} expected_quads_if_balanced={expect if exact else "NA"}')
print(f"SUMMARY port_nodes={sum(1 for l in probe if l.startswith('PROBE port_node'))}")
