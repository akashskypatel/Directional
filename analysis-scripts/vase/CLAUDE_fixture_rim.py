#!/usr/bin/env python3
"""CLAUDE_fixture_rim.py MESH TARGET_DUMP PROBE_STDERR (scratch; model numbers, not the producer).
Mandatory (M) arcs from PROBE arc lines. A source edge is a rim edge when it is a mesh boundary edge, else a feature
edge. Chain model (the producer's stop rule as read): a rim arc chains through a node of total degree 2 (no trace arc,
two mandatory arcs) and continues on the same rail; feature arcs are never merged (both ends are stops). Count per
span n = max(1, round(sum of L/hbar)), hbar = mean of the per-vertex target at the arc ends (length weighted).
Reports: M arcs (rim/feature), total length, source edges per h (mean local h), unchained vs chained model counts,
producer preferred sum over M arcs, exactly collinear rim joins (option iii)."""
import re
import sys
from collections import Counter, defaultdict
import numpy as np

mesh_path, tgt_path, probe_path = sys.argv[1], sys.argv[2], sys.argv[3]
if mesh_path.endswith('.off'):
    tok = open(mesh_path).read().split(); nv, nf = int(tok[1]), int(tok[2])
    V = np.array([float(x) for x in tok[4:4 + 3 * nv]]).reshape(nv, 3)
    pos = 4 + 3 * nv; F = []
    for _ in range(nf):
        k = int(tok[pos]); F.append([int(x) for x in tok[pos + 1:pos + 1 + k]]); pos += 1 + k
else:
    Vl, F = [], []
    for line in open(mesh_path):
        p = line.split()
        if not p: continue
        if p[0] == 'v': Vl.append([float(x) for x in p[1:4]])
        elif p[0] == 'f': F.append([int(t.split('/')[0]) - 1 for t in p[1:]])
    V = np.array(Vl)
T = np.loadtxt(tgt_path)[:, 0]
use = Counter()
for f in F:
    for a, b in zip(f, f[1:] + f[:1]): use[(min(a, b), max(a, b))] += 1
arcs = {}
for line in open(probe_path, errors='replace'):
    m = re.match(r'PROBE  arc region=(\d+) run=(\d+) arc=(\d+) kind=(\w) pref=(\S+) count=(\S+) first=(-?\d+):(-?\d+) second=(-?\d+):(-?\d+)', line)
    if m and int(m.group(3)) not in arcs:
        arcs[int(m.group(3))] = dict(kind=m.group(4), pref=int(m.group(5)), n1=int(m.group(7)), v1=int(m.group(8)),
                                     n2=int(m.group(9)), v2=int(m.group(10)))
deg = Counter()
for a, d in arcs.items():
    deg[d['n1']] += 1; deg[d['n2']] += 1
M = {a: d for a, d in arcs.items() if d['kind'] == 'M'}
rows = []
for a, d in M.items():
    va, vb = d['v1'], d['v2']
    L = float(np.linalg.norm(V[va] - V[vb])) if va != vb else 0.0
    hb = 0.5 * (T[va] + T[vb])
    rim = use[(min(va, vb), max(va, vb))] == 1
    rows.append(dict(arc=a, L=L, hb=hb, m=L / hb if hb > 0 else 0.0, rim=rim, n1=d['n1'], n2=d['n2'], pref=d['pref'], v1=va, v2=vb))
rim_rows = [r for r in rows if r['rim']]; feat_rows = [r for r in rows if not r['rim']]
Ltot = sum(r['L'] for r in rows); mtot = sum(r['m'] for r in rows)
print(f'M arcs={len(rows)} rim={len(rim_rows)} feature={len(feat_rows)} total_length={Ltot:.4f} '
      f'source_edges_per_h={len(rows) / mtot if mtot else float("nan"):.2f} (local h) producer_pref_sum={sum(r["pref"] for r in rows)}')
unch = sum(max(1, int(round(r['m']))) for r in rows)
# chain model over rim arcs
by_node = defaultdict(list)
for r in rim_rows:
    by_node[r['n1']].append(r); by_node[r['n2']].append(r)
seen = set(); chains = []
def is_pass(node):
    return deg[node] == 2 and len(by_node[node]) == 2
for r in rim_rows:
    if r['arc'] in seen: continue
    # walk to the chain start
    cur = r; start_node = r['n1']
    while is_pass(start_node) and by_node[start_node][0]['arc'] != by_node[start_node][1]['arc']:
        other = [x for x in by_node[start_node] if x['arc'] != cur['arc']]
        if not other or other[0]['arc'] in seen: break
        cur = other[0]; start_node = cur['n2'] if cur['n1'] == start_node else cur['n1']
        if cur['arc'] == r['arc']: break
    # now walk forward from the chain start through pass-through nodes
    chain = []; node = start_node; nxt = cur
    while True:
        chain.append(nxt); seen.add(nxt['arc'])
        end = nxt['n2'] if nxt['n1'] == node else nxt['n1']
        if not is_pass(end): break
        cand = [x for x in by_node[end] if x['arc'] != nxt['arc']]
        if not cand or cand[0]['arc'] in seen or cand[0]['arc'] == chain[0]['arc']: break
        node = end; nxt = cand[0]
    chains.append(chain)
chain_counts = [max(1, int(round(sum(x['m'] for x in c)))) for c in chains]
feat_counts = sum(max(1, int(round(r['m']))) for r in feat_rows)
collinear = 0; joins = 0
for c in chains:
    for x, y in zip(c, c[1:]):
        P = [V[x['v1']], V[x['v2']], V[y['v2']]]
        e1 = P[1] - P[0]; e2 = P[2] - P[1]
        joins += 1
        if np.linalg.norm(np.cross(e1, e2)) <= 1e-10 * np.linalg.norm(e1) * np.linalg.norm(e2): collinear += 1
rim_unch = sum(max(1, int(round(r['m']))) for r in rim_rows)
rim_chain = sum(chain_counts)
print(f'rim: unchained model count={rim_unch} | chained model: chains={len(chains)} count={rim_chain} '
      f'(rim joins={joins}, exactly collinear={collinear}) | feature count (never merged)={feat_counts}')
print(f'totals: unchained model={unch} chained model={rim_chain + feat_counts}')
