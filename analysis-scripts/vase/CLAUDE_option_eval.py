#!/usr/bin/env python3
"""CLAUDE_option_eval.py MODE MESH TARGET_DUMP STDERR THETA_DEG DIST_FRACTION (scratch; model, derived from producer stops).
MODE 'pieces' (vase): polylines = the producer's chains (PROBE_PIECE exact endpoints, CHAIN_ARCS order).
MODE 'mesh' (fixtures): polylines = mesh boundary segments between the producer's CHAIN_STOPS vertices (multi-edge only).
Option (ii) model: a stop-bounded polyline is accepted as one quad run if every bend passed inside a quad is below THETA
and every interior vertex lies within DIST_FRACTION * local h of its quad chord (equal-metric breakpoints, verified on the
vase). Violations split the polyline at the worst interior vertex (recursive). THETA 180 and DIST 1e9 = current chain rule.
Counts = sum of max(1, round(metric)) per leaf; reports leaves, quads, max chord/h, max turn passed."""
import math
import re
import sys
import numpy as np
from collections import Counter, defaultdict

mode, mesh, tgt, stderr_path = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4]
theta = float(sys.argv[5]); dfrac = float(sys.argv[6])
T = np.loadtxt(tgt)[:, 0]
if mesh.endswith('.obj'):
    V = np.array([[float(x) for x in l.split()[1:4]] for l in open(mesh) if l.startswith('v ')])
else:
    tok = open(mesh).read().split(); nv = int(tok[1])
    V = np.array([float(x) for x in tok[4:4 + 3 * nv]]).reshape(nv, 3)
assert len(V) == len(T)
rho = 1.0 / T

def rho_at(a, b, t):
    return rho[a] + t * (rho[b] - rho[a]), T[a] + t * (T[b] - T[a])

polys = []  # each: list of (xyz, rho, h) for points along a stop-to-stop polyline
if mode == 'pieces':
    pieces = {}; chains = []
    for line in open(stderr_path, errors='replace'):
        m = re.match(r'PROBE_PIECE first=(\d+) k=(\d+) a=(\S+) b=(\S+)', line)
        if m: pieces.setdefault((int(m.group(1)), int(m.group(2))), (m.group(3), m.group(4)))
        m = re.match(r'CHAIN_ARCS n=(\d+) ids=(.*)', line)
        if m:
            ids = [int(x) for x in m.group(2).strip().strip(',').split(',') if x != '']
            if ids and ids not in chains: chains.append(ids)
    def desc_point(desc):
        if desc.startswith('V'):
            v = int(desc[1:]); return V[v], rho[v], T[v]
        key, par = desc[1:].split(':'); a, b = (int(x) for x in key.split('-'))
        num, den = par.split('/'); t = float(num) / float(den) if len(num) < 300 else float(int(num) / int(den))
        r, h = rho_at(a, b, t)
        return V[a] + t * (V[b] - V[a]), r, h
    for ids in chains:
        pts = []
        for arc in ids:
            k = 0
            while (arc, k) in pieces:
                a_desc, b_desc = pieces[(arc, k)]
                pa = desc_point(a_desc); pb = desc_point(b_desc)
                if not pts: pts.append(pa)
                pts.append(pb); k += 1
        polys.append(pts)
elif mode == 'mesh':
    use = Counter(); F = []
    for line in open(mesh):
        p = line.split()
        if p and p[0] == 'f': F.append([int(t.split('/')[0]) - 1 for t in p[1:]])
    for f in F:
        for a, b in zip(f, f[1:] + f[:1]): use[(min(a, b), max(a, b))] += 1
    adj = defaultdict(list)
    for (a, b), c in use.items():
        if c == 1: adj[a].append(b); adj[b].append(a)
    stops = set()
    for line in open(stderr_path, errors='replace'):
        m = re.match(r'CHAIN_STOPS count=(\d+) vertices=(.*)', line)
        if m: stops = set(int(x) for x in m.group(2).strip().strip(',').split(',') if x != '')
    seen = set()
    for s0 in sorted(adj):
        if s0 in seen: continue
        cyc = [s0]; seen.add(s0); prev = None; cur = s0
        while True:
            nxt = [w for w in adj[cur] if w != prev]
            w = nxt[0] if nxt else adj[cur][0]
            if w == s0: break
            cyc.append(w); seen.add(w); prev, cur = cur, w
        n = len(cyc); idx = [i for i, v in enumerate(cyc) if v in stops]
        for j in range(len(idx)):
            i0 = idx[j]; i1 = idx[(j + 1) % len(idx)]
            seq = [cyc[i0]]; i = i0
            while True:
                i = (i + 1) % n; seq.append(cyc[i])
                if i == i1: break
            if len(seq) - 1 >= 2:
                polys.append([(V[v], rho[v], T[v]) for v in seq])
else:
    raise SystemExit('mode must be pieces or mesh')

def evaluate(pts):
    """returns (count, max_chord_over_h, max_turn_passed, leaves) for a polyline with the equal-metric rule."""
    P = np.array([p[0] for p in pts]); R = np.array([p[1] for p in pts]); H = np.array([p[2] for p in pts])
    seg = np.linalg.norm(np.diff(P, axis=0), axis=1)
    Mt = seg * (R[:-1] + R[1:]) / 2.0
    S = np.concatenate([[0.0], np.cumsum(seg)]); C = np.concatenate([[0.0], np.cumsum(Mt)])
    turns = np.zeros(len(P))
    for t in range(1, len(P) - 1):
        ua = P[t] - P[t - 1]; ub = P[t + 1] - P[t]
        turns[t] = math.degrees(math.atan2(np.linalg.norm(np.cross(ua, ub)), float(np.dot(ua, ub))))
    return P, R, H, seg, S, C, turns

def check_range(i, j, data):
    """polyline points i..j (inclusive). returns (n, worst_chord_ratio, worst_chord_vertex, worst_turn, worst_turn_vertex)."""
    P, R, H, seg, S, C, turns = data
    M = C[j] - C[i]
    n = max(1, int(round(M)))
    if j - i < 2: return n, 0.0, None, 0.0, None
    Ms = C[i:j + 1] - C[i]; Ss = S[i:j + 1] - S[i]; Pp = P[i:j + 1]
    bpS = []
    for k in range(n + 1):
        tgt_m = M * k / n
        t = min(max(np.searchsorted(Ms, tgt_m, side='right') - 1, 0), len(Ms) - 2)
        r0 = R[i + t]; r1 = R[i + t + 1]; l = seg[i + t]
        c0 = tgt_m - Ms[t]
        A = l * (r1 - r0) / 2.0; B = l * r0
        u = c0 / B if abs(A) < 1e-15 * max(1.0, B) else (-B + math.sqrt(B * B + 4.0 * A * c0)) / (2.0 * A)
        bpS.append(Ss[t] + min(max(u, 0.0), 1.0) * l)
    bpS[0] = 0.0; bpS[-1] = Ss[-1]
    worst = 0.0; wv = None; wt = 0.0; wtv = None
    for q in range(n):
        s0, s1 = bpS[q], bpS[q + 1]
        A = np.array([np.interp(s0, Ss, Pp[:, c]) for c in range(3)]); B = np.array([np.interp(s1, Ss, Pp[:, c]) for c in range(3)])
        d = B - A; dd = float(np.dot(d, d))
        for t in range(1, len(Pp) - 1):
            if s0 + 1e-12 < Ss[t] < s1 - 1e-12:
                w = 0.0 if dd == 0 else float(np.clip(np.dot(Pp[t] - A, d) / dd, 0, 1))
                dist = float(np.linalg.norm(Pp[t] - (A + w * d)))
                ratio = dist / H[i + t]
                if ratio > worst: worst = ratio; wv = i + t
                if turns[i + t] > wt: wt = turns[i + t]; wtv = i + t
    return n, worst, wv, wt, wtv

def split_eval(pts, lo, hi, data, dist_limit, theta_limit, leaves):
    n, worst, wv, wt, wtv = check_range(lo, hi, data)
    bad_turn = wt >= theta_limit
    bad_dist = worst > dist_limit
    if (bad_turn or bad_dist) and hi - lo >= 2:
        k = wtv if bad_turn else wv
        split_eval(pts, lo, k, data, dist_limit, theta_limit, leaves)
        split_eval(pts, k, hi, data, dist_limit, theta_limit, leaves)
    else:
        leaves.append((lo, hi, n, worst, wt))

total_q = 0; leaves_all = 0; worst_chord = 0.0; worst_turn = 0.0; base_q = 0; pieces_n = 0
for pts in polys:
    data = evaluate(pts)
    leaves = []
    split_eval(pts, 0, len(pts) - 1, data, dfrac, theta, leaves)
    total_q += sum(l[2] for l in leaves); leaves_all += len(leaves)
    worst_chord = max([worst_chord] + [l[3] for l in leaves]); worst_turn = max([worst_turn] + [l[4] for l in leaves])
    base_q += max(1, int(round(data[5][-1] - data[5][0])))
    pieces_n += 1
print(f'MODE={mode} theta={theta:g} dist_fraction={dfrac:g} polylines={pieces_n} leaves={leaves_all} quads_model={total_q} '
      f'(no-split quads={base_q}) max_chord/h={worst_chord:.4f} max_turn_passed={worst_turn:.2f}')
