#!/usr/bin/env python3
"""CLAUDE_fixture_chain.py MESH.obj TARGET_DUMP CHAIN_STDERR (scratch; derived from mesh + producer's stops, not a run).
Rim = mesh boundary loops. Metric per edge = length*(rho_a+rho_b)/2, rho = 1/target (producer's affine rule, verified on the
vase). Stops = the producer's CHAIN_STOPS vertices. Segments = pieces of each loop between consecutive stops; multi-edge
segments are chains (validated against the producer's CHAIN_ARCS sizes). Counts: unchained = sum max(1, round(M_e));
chained = chains as max(1, round(sum M_e)) + singleton edges. Chord model: equal-metric breakpoints (verified on the vase
to 0.000 error) on each chain; distance of interior polyline vertices to each quad chord (absolute and / local h)."""
import re
import sys
from collections import Counter, defaultdict
import math
import numpy as np

mesh, tgt, cstd = sys.argv[1], sys.argv[2], sys.argv[3]
V = []; F = []
for line in open(mesh):
    p = line.split()
    if not p: continue
    if p[0] == 'v': V.append([float(x) for x in p[1:4]])
    elif p[0] == 'f': F.append([int(t.split('/')[0]) - 1 for t in p[1:]])
V = np.array(V); T = np.loadtxt(tgt)[:, 0]
assert len(T) == len(V), (len(T), len(V))
rho = 1.0 / T
use = Counter()
for f in F:
    for a, b in zip(f, f[1:] + f[:1]): use[(min(a, b), max(a, b))] += 1
bnd = [e for e, c in use.items() if c == 1]
adj = defaultdict(list)
for a, b in bnd: adj[a].append(b); adj[b].append(a)
stops = set(); chain_lines = set()
for line in open(cstd, errors='replace'):
    m = re.match(r'CHAIN_STOPS count=(\d+) vertices=(.*)', line)
    if m:
        stops = set(int(x) for x in m.group(2).strip().strip(',').split(',') if x != '')
    m = re.match(r'CHAIN_ARCS n=(\d+) ids=(.*)', line)
    if m: chain_lines.add(m.group(2).strip())
chain_sizes = sorted(len([x for x in l.strip().strip(',').split(',') if x != '']) for l in chain_lines)  # de-duplicated by arc ids
# loops as vertex cycles
seen = set(); loops = []
for s0 in sorted(adj):
    if s0 in seen: continue
    cyc = [s0]; seen.add(s0); prev = None; cur = s0
    while True:
        nxt = [w for w in adj[cur] if w != prev]
        if not nxt: break
        w = nxt[0] if (prev is not None or len(adj[cur]) == 1) else adj[cur][0]
        if w == s0: break
        if w in seen and w != s0: break
        cyc.append(w); seen.add(w); prev, cur = cur, w
    loops.append(cyc)
def M_edge(a, b):
    return float(np.linalg.norm(V[a] - V[b])) * (rho[a] + rho[b]) / 2.0
segments = []  # (list of vertices along the segment, edges)
for cyc in loops:
    n = len(cyc)
    idx = [i for i, v in enumerate(cyc) if v in stops]
    if not idx:
        segments.append((cyc + [cyc[0]], 'cycle')); continue
    for j in range(len(idx)):
        i0 = idx[j]; i1 = idx[(j + 1) % len(idx)]
        verts = [cyc[i0]]; i = i0
        while True:
            i = (i + 1) % n; verts.append(cyc[i])
            if i == i1: break
        segments.append((verts, 'seg'))
edges_total = sum(len(v) - 1 for v, _ in segments if _ == 'seg') + sum(len(v) - 1 for v, _ in segments if _ == 'cycle')
M_total = 0.0; unch = 0; chained = 0; multi = []
for verts, kind in segments:
    Ms = [M_edge(verts[t], verts[t + 1]) for t in range(len(verts) - 1)]
    M_total += sum(Ms); unch += sum(max(1, round(m)) for m in Ms)
    if len(Ms) >= 2 and kind == 'seg':
        multi.append(len(Ms)); chained += max(1, round(sum(Ms)))
    else:
        chained += sum(max(1, round(m)) for m in Ms)
sizes_ok = sorted(multi) == chain_sizes if chain_sizes else (not multi)
# chord model for chains
wd = 0.0; wh = 1.0; wt = 0.0
for verts, kind in segments:
    if kind != 'seg' or len(verts) - 1 < 2: continue
    P = V[verts]; e = np.diff(P, axis=0); seg = np.linalg.norm(e, axis=1)
    S = np.concatenate([[0.0], np.cumsum(seg)]); L = S[-1]
    hv = T[verts]
    Mt = [seg[t] * (rho[verts[t]] + rho[verts[t + 1]]) / 2.0 for t in range(len(seg))]
    C = np.concatenate([[0.0], np.cumsum(Mt)]); M = C[-1]
    nq = max(1, round(M))
    turns = [0.0] * len(P)
    for t in range(1, len(P) - 1):
        ua = P[t] - P[t - 1]; ub = P[t + 1] - P[t]
        turns[t] = math.degrees(math.atan2(np.linalg.norm(np.cross(ua, ub)), float(np.dot(ua, ub))))
    # breakpoints at equal metric ordinals (model; piecewise quadratic inverse)
    bp = [0.0]
    for k in range(1, nq):
        tgt_m = M * k / nq
        t = min(max(np.searchsorted(C, tgt_m, side='right') - 1, 0), len(seg) - 1)
        c0 = tgt_m - C[t]; l = seg[t]
        A = l * (rho[verts[t + 1]] - rho[verts[t]]) / 2.0; B = l * rho[verts[t]]
        u = c0 / B if abs(A) < 1e-15 * max(1.0, B) else (-B + math.sqrt(B * B + 4.0 * A * c0)) / (2.0 * A)
        bp.append(S[t] + min(max(u, 0.0), 1.0) * l)
    bp.append(L)
    for q in range(nq):
        s0, s1 = bp[q], bp[q + 1]
        A = np.array([np.interp(s0, S, P[:, c]) for c in range(3)]); B = np.array([np.interp(s1, S, P[:, c]) for c in range(3)])
        d = B - A; dd = float(np.dot(d, d))
        for t in range(1, len(P) - 1):
            if s0 + 1e-12 < S[t] < s1 - 1e-12:
                w = 0.0 if dd == 0 else float(np.clip(np.dot(P[t] - A, d) / dd, 0, 1))
                dist = float(np.linalg.norm(P[t] - (A + w * d)))
                if dist > wd: wd = dist; wh = hv[t]
                wt = max(wt, turns[t])
n_loops = len(loops)
print(f'{mesh.split("/")[-1]:<22} loops={n_loops} rim_edges={len(bnd)} M_rim(div at target)={M_total:8.3f} edges_per_div={len(bnd) / M_total if M_total else float("nan"):.3f} '
      f'stops={len(stops)} chains={len(multi)} chain_sizes={sorted(set(multi)) if multi else "-"} singles={sum(1 for v,k in segments if k=="seg" and len(v)-1==1)} '
      f'chain_sizes_match_producer={sizes_ok} unch={unch} chained={chained} delta={chained - unch} '
      f'maxchord_abs={wd:.5f} maxchord/h={(wd / wh) if wd else 0.0:.4f} maxturn_passed={wt:.2f}')
