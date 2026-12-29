#!/usr/bin/env python3
"""CLAUDE_chain_eval2.py MESH.off TARGET_DUMP ARCS_STDERR CHAIN_STDERR (scratch; derived, not the producer).
Metric: rho = 1/target affine on each source edge, so the edge integral is length*(rho_a+rho_b)/2 (exact for affine rho).
Model breakpoints: equal metric ordinals k*M/n along the chain (quadratic inverse per edge).
Producer breakpoints (PROBE_BP/PROBE_PIECE lines, if present): piece index + local fraction num/den along the piece.
Per chain: producer pref vs round(M), producer count n, M/n, max chord distance to the rim polyline (absolute and / local h),
largest turning angle passed inside a quad, and (if present) the producer's breakpoints vs the model's (max shift / h)."""
import re
import sys
from collections import defaultdict
import numpy as np

off = open(sys.argv[1]).read().split()
nv = int(off[1]); V = np.array([float(x) for x in off[4:4 + 3 * nv]]).reshape(nv, 3)
T = np.loadtxt(sys.argv[2])[:, 0]
arc_end = {}
for line in open(sys.argv[3], errors='replace'):
    m = re.match(r'PROBE  arc region=(\d+) run=(\d+) arc=(\d+) kind=(\w) pref=(\S+) count=(\S+) first=(\d+):(-?\d+) second=(\d+):(-?\d+)', line)
    if m: arc_end.setdefault(int(m.group(3)), (int(m.group(8)), int(m.group(10))))
chains = []; pref = {}; cnt = {}; pieces = defaultdict(list); bps = defaultdict(dict)
for line in open(sys.argv[4], errors='replace'):
    m = re.match(r'CHAIN_ARCS n=(\d+) ids=(.*)', line)
    if m:
        ids = [int(x) for x in m.group(2).strip().strip(',').split(',') if x != '']
        if ids and ids not in chains: chains.append(ids)
    m = re.match(r'PROBE_SPAN first=(\d+) pref=(\S+) count=(\S+)', line)
    if m: pref[int(m.group(1))] = int(m.group(2)); cnt[int(m.group(1))] = int(m.group(3))
    m = re.match(r'PROBE_PIECE first=(\d+) k=(\d+) a=(-?\d+) b=(-?\d+)', line)
    if m: pieces[int(m.group(1))].append((int(m.group(3)), int(m.group(4))))
    m = re.match(r'PROBE_BP first=(\d+) ord=(\d+) piece=(\d+) num=(\S+) den=(\S+)', line)
    if m: bps[int(m.group(1))][int(m.group(2))] = (int(m.group(3)), int(m.group(4)), int(m.group(5)))

def vertex_path(ids):
    ends = [arc_end[a] for a in ids]
    if len(ids) == 1: return list(ends[0])
    common = set(ends[0]) & set(ends[1])
    c = next(iter(common)) if common else ends[0][1]
    path = [ends[0][0] if ends[0][1] == c else ends[0][1], c]
    for a, b in ends[1:]:
        path.append(b if a == path[-1] else a)
    return path

print('first arcs  L_chain    pref  round(M) n_prod  M/n    maxchord_abs  /h_loc   maxturn  bp_shift/h(prod vs model)')
for ids in chains:
    path = vertex_path(ids)
    P = V[path]; Tv = T[path]; rho = 1.0 / Tv
    seg = np.linalg.norm(np.diff(P, axis=0), axis=1)
    S = np.concatenate([[0.0], np.cumsum(seg)]); L = S[-1]
    Mt = seg * (rho[:-1] + rho[1:]) / 2.0
    C = np.concatenate([[0.0], np.cumsum(Mt)]); M = C[-1]
    n = cnt.get(ids[0], max(1, int(round(M))))
    p = pref.get(ids[0], None)
    # model breakpoints: equal metric ordinals
    model_s = [0.0]
    for k in range(1, n):
        tgt = M * k / n
        t = min(max(np.searchsorted(C, tgt, side='right') - 1, 0), len(seg) - 1)
        c0 = tgt - C[t]; l = seg[t]
        A = l * (rho[t + 1] - rho[t]) / 2.0; B = l * rho[t]
        if abs(A) < 1e-15 * max(1.0, B): u = c0 / B if B else 0.0
        else: u = (-B + np.sqrt(B * B + 4.0 * A * c0)) / (2.0 * A)
        model_s.append(S[t] + min(max(u, 0.0), 1.0) * l)
    model_s.append(L)
    model_s = np.array(model_s)
    # producer breakpoints if printed
    prod_s = None
    if ids[0] in bps and len(bps[ids[0]]) == n + 1 and ids[0] in pieces:
        pc = pieces[ids[0]]
        pstart = [0.0]
        for a, b in pc: pstart.append(pstart[-1] + float(np.linalg.norm(V[b] - V[a])) if a >= 0 and b >= 0 else pstart[-1])
        prod_s = []
        for k in range(n + 1):
            piece, num, den = bps[ids[0]][k]
            a, b = pc[piece]
            l = float(np.linalg.norm(V[b] - V[a])) if a >= 0 and b >= 0 else 0.0
            prod_s.append(pstart[piece] + (num / den) * l)
        prod_s = np.array(prod_s)
    bp_s = prod_s if prod_s is not None else model_s
    # chord distance of polyline vertices strictly inside each quad, and turns passed
    wd = 0.0; wh = 1.0; wt = 0.0
    turns = [0.0]
    for t in range(1, len(P) - 1):
        a = P[t] - P[t - 1]; b = P[t + 1] - P[t]
        na = np.linalg.norm(a); nb = np.linalg.norm(b)
        turns.append(0.0 if na == 0 or nb == 0 else np.degrees(np.arctan2(np.linalg.norm(np.cross(a, b)), np.dot(a, b))))
    turns = np.array(turns + [0.0])
    for q in range(n):
        s0, s1 = bp_s[q], bp_s[q + 1]
        A = np.array([np.interp(s0, S, P[:, c]) for c in range(3)]); B = np.array([np.interp(s1, S, P[:, c]) for c in range(3)])
        d = B - A; dd = float(np.dot(d, d))
        for t in range(1, len(P) - 1):
            if s0 + 1e-12 < S[t] < s1 - 1e-12:
                w = 0.0 if dd == 0 else float(np.clip(np.dot(P[t] - A, d) / dd, 0, 1))
                dist = float(np.linalg.norm(P[t] - (A + w * d)))
                if dist > wd: wd = dist; wh = Tv[t]
                wt = max(wt, turns[t])
    shift = 0.0
    if prod_s is not None:
        h_at = np.interp(model_s, S, Tv)
        shift = float(np.max(np.abs(prod_s - model_s) / np.maximum(h_at, 1e-12)))
    print(f'{ids[0]:>5} {len(ids):>4} {L:8.4f} {str(p):>6} {M:8.3f} {n:>6}  {M / n:6.3f}  {wd:12.5f}  {wd / wh:7.4f}  {wt:7.2f}  '
          f'{("%.4f" % shift) if prod_s is not None else "model-only"}')
