#!/usr/bin/env python3
"""CLAUDE_iv_check.py MESH.obj TARGET_DUMP CHAIN_STDERR THETA_DEG DIST_FRACTION (scratch; derived per arc).
Per rim edge: M_e = length*(rho_a+rho_b)/2 (producer metric), short = M_e < 1 (edge shorter than one wanted quad edge).
Option (iv) model: stop-to-stop runs of consecutive SHORT edges (>= 2 edges) are candidate chains, split by the
(theta, d) rule of CLAUDE_option_eval.py; every other edge stays its own span with count max(1, round(M_e))."""
import math
import re
import sys
from collections import Counter, defaultdict
import numpy as np

mesh, tgt, cstd = sys.argv[1], sys.argv[2], sys.argv[3]
theta = float(sys.argv[4]); dfrac = float(sys.argv[5])
V = []; F = []
for line in open(mesh):
    p = line.split()
    if not p: continue
    if p[0] == 'v': V.append([float(x) for x in p[1:4]])
    elif p[0] == 'f': F.append([int(t.split('/')[0]) - 1 for t in p[1:]])
V = np.array(V); T = np.loadtxt(tgt)[:, 0]; assert len(T) == len(V)
rho = 1.0 / T
use = Counter()
for f in F:
    for a, b in zip(f, f[1:] + f[:1]): use[(min(a, b), max(a, b))] += 1
adj = defaultdict(list)
for (a, b), c in use.items():
    if c == 1: adj[a].append(b); adj[b].append(a)
stops = set()
for line in open(cstd, errors='replace'):
    m = re.match(r'CHAIN_STOPS count=(\d+) vertices=(.*)', line)
    if m: stops = set(int(x) for x in m.group(2).strip().strip(',').split(',') if x != '')
def M_e(a, b):
    return float(np.linalg.norm(V[a] - V[b])) * (rho[a] + rho[b]) / 2.0
def h_e(a, b):
    return 0.5 * (T[a] + T[b])
loops = []; seen = set()
for s0 in sorted(adj):
    if s0 in seen: continue
    cyc = [s0]; seen.add(s0); prev = None; cur = s0
    while True:
        nxt = [w for w in adj[cur] if w != prev]
        w = nxt[0] if nxt else adj[cur][0]
        if w == s0: break
        cyc.append(w); seen.add(w); prev, cur = cur, w
    loops.append(cyc)
edges = []  # (loop index, position, a, b)
for li, cyc in enumerate(loops):
    n = len(cyc)
    for i in range(n): edges.append((cyc[i], cyc[(i + 1) % n]))
Ms = np.array([M_e(a, b) for a, b in edges]); Ls = np.array([float(np.linalg.norm(V[a] - V[b])) for a, b in edges])
Hs = np.array([h_e(a, b) for a, b in edges]); ratio = Ls / Hs
short = Ms < 1.0
print(f'{mesh.split("/")[-1]:<20} rim_edges={len(edges)} M_total={Ms.sum():.3f} min_M_e={Ms.min():.4f} (edge {int(Ms.argmin())}) '
      f'edges_with_M_e_below_1={int(short.sum())} min_len/h={ratio.min():.4f} edges_len_below_h={int((ratio < 1).sum())}')
if len(sys.argv) > 6 and sys.argv[6] == 'detail':
    print('  short edges (M_e):', [round(float(Ms[i]), 3) for i in np.where(short)[0]])
# (iv) model on rim with stops: unchanged edges keep max(1, round(M)); short runs between stops may merge
if stops:
    chain_quads = 0; plain = 0
    # rebuild loops as stop-to-stop segments
    seg_total = 0
    for cyc in loops:
        n = len(cyc)
        idx = [i for i, v in enumerate(cyc) if v in stops]
        if not idx:
            plain += sum(max(1, round(M_e(cyc[i], cyc[(i + 1) % n]))) for i in range(n)); continue
        for j in range(len(idx)):
            i0 = idx[j]; i1 = idx[(j + 1) % len(idx)]
            seq = [cyc[i0]]; i = i0
            while True:
                i = (i + 1) % n; seq.append(cyc[i])
                if i == i1: break
            # split seq into maximal runs of short edges
            k = 0; m = len(seq) - 1
            ed = [(seq[t], seq[t + 1]) for t in range(m)]
            runs = []; cur = []
            for (a, b) in ed:
                if M_e(a, b) < 1.0: cur.append((a, b))
                else:
                    if cur: runs.append(cur); cur = []
                    plain += max(1, round(M_e(a, b)))
            if cur: runs.append(cur)
            for run in runs:
                if len(run) == 1:
                    plain += max(1, round(M_e(*run[0]))); continue
                pts = [run[0][0]] + [b for _, b in run]
                # reuse the option (ii) split: greedy recursion on the polyline
                P = V[pts]; R = rho[pts]; H = T[pts]
                seg = np.linalg.norm(np.diff(P, axis=0), axis=1)
                C = np.concatenate([[0.0], np.cumsum(seg * (R[:-1] + R[1:]) / 2.0)])
                S = np.concatenate([[0.0], np.cumsum(seg)])
                turns = np.zeros(len(P))
                for t in range(1, len(P) - 1):
                    ua = P[t] - P[t - 1]; ub = P[t + 1] - P[t]
                    turns[t] = math.degrees(math.atan2(np.linalg.norm(np.cross(ua, ub)), float(np.dot(ua, ub))))
                def check(lo, hi):
                    M = C[hi] - C[lo]; nq = max(1, int(round(M)))
                    if hi - lo < 2: return nq, 0.0, None, 0.0, None
                    Ms2 = C[lo:hi + 1] - C[lo]; Ss = S[lo:hi + 1] - S[lo]; Pp = P[lo:hi + 1]
                    bp = []
                    for q in range(nq + 1):
                        tm = M * q / nq
                        t = min(max(np.searchsorted(Ms2, tm, side='right') - 1, 0), len(Ms2) - 2)
                        r0 = R[lo + t]; r1 = R[lo + t + 1]; l = seg[lo + t]; c0 = tm - Ms2[t]
                        A = l * (r1 - r0) / 2.0; B = l * r0
                        u = c0 / B if abs(A) < 1e-15 * max(1.0, B) else (-B + math.sqrt(B * B + 4.0 * A * c0)) / (2.0 * A)
                        bp.append(Ss[t] + min(max(u, 0.0), 1.0) * l)
                    bp[0] = 0.0; bp[-1] = Ss[-1]
                    worst = 0.0; wv = None; wt = 0.0; wtv = None
                    for q in range(nq):
                        s0, s1 = bp[q], bp[q + 1]
                        A = np.array([np.interp(s0, Ss, Pp[:, c]) for c in range(3)]); B2 = np.array([np.interp(s1, Ss, Pp[:, c]) for c in range(3)])
                        d = B2 - A; dd = float(np.dot(d, d))
                        for t in range(1, len(Pp) - 1):
                            if s0 + 1e-12 < Ss[t] < s1 - 1e-12:
                                w = 0.0 if dd == 0 else float(np.clip(np.dot(Pp[t] - A, d) / dd, 0, 1))
                                dist = float(np.linalg.norm(Pp[t] - (A + w * d)))
                                rr = dist / H[lo + t]
                                if rr > worst: worst = rr; wv = lo + t
                                if turns[lo + t] > wt: wt = turns[lo + t]; wtv = lo + t
                    return nq, worst, wv, wt, wtv
                leaves = []
                def rec(lo, hi):
                    nq, worst, wv, wt, wtv = check(lo, hi)
                    if (wt >= theta or worst > dfrac) and hi - lo >= 2:
                        kk = wtv if wt >= theta else wv
                        rec(lo, kk); rec(kk, hi)
                    else:
                        leaves.append(nq)
                rec(0, len(pts) - 1)
                chain_quads += sum(leaves)
                seg_total += 1
    print(f'  option (iv) theta={theta:g} d={dfrac:g}: short-run quads={chain_quads} plus unchanged edges={plain} total={chain_quads + plain}')
