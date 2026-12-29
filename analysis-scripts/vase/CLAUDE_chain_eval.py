#!/usr/bin/env python3
"""CLAUDE_chain_eval.py MESH.off TARGET_DUMP ARCS_STDERR CHAIN_STDERR (scratch; derived numbers, not the producer).
ARCS_STDERR: a run with PROBE arc lines (unchained, passes validation) giving arc endpoints, kind, pref, count.
CHAIN_STDERR: a chained run with CHAIN_ARCS (ordered arc ids per chain) and PROBE_SPAN (first arc, pref, count).
Per chain: L (exact polyline length), local h = length-weighted mean of the per-vertex target along the chain,
spacing = (L/count)/hbar, breakpoints at equal metric positions (int ds / h), largest chord distance to the polyline
between breakpoints (absolute and / hbar) and the largest turning angle passed over inside a quad edge."""
import re
import sys
import numpy as np

off = open(sys.argv[1]).read().split()
nv = int(off[1]); V = np.array([float(x) for x in off[4:4 + 3 * nv]]).reshape(nv, 3)
T = np.loadtxt(sys.argv[2])
hv = T[:, 0]
arc_end = {}; kind = {}
for line in open(sys.argv[3], errors='replace'):
    m = re.match(r'PROBE  arc region=(\d+) run=(\d+) arc=(\d+) kind=(\w) pref=(\S+) count=(\S+) first=(\d+):(-?\d+) second=(\d+):(-?\d+)', line)
    if m:
        a = int(m.group(3))
        arc_end.setdefault(a, (int(m.group(8)), int(m.group(10))))
        kind.setdefault(a, m.group(4))
chains = []; spans = {}
for line in open(sys.argv[4], errors='replace'):
    m = re.match(r'CHAIN_ARCS n=(\d+) ids=(.*)', line)
    if m:
        ids = [int(x) for x in m.group(2).strip().strip(',').split(',') if x != '']
        if ids and ids not in chains: chains.append(ids)
    m = re.match(r'PROBE_SPAN first=(\d+) pref=(\S+) count=(\S+)', line)
    if m: spans.setdefault(int(m.group(1)), (int(m.group(2)), int(m.group(3))))

def vertex_path(ids):
    ends = [arc_end[a] for a in ids]
    if len(ids) == 1: return list(ends[0])
    path = []
    # orient arc0 so that its end is the common vertex with arc1
    common = set(ends[0]) & set(ends[1])
    c = next(iter(common)) if common else ends[0][1]
    path.append(ends[0][0] if ends[0][1] == c else ends[0][1])
    path.append(c)
    for k in range(1, len(ids)):
        a, b = ends[k]
        cur = path[-1]
        nxt = b if a == cur else a
        if a == cur and b == cur: nxt = cur
        path.append(nxt)
    return path

def h_on(x, s, ts):
    return np.interp(x, s, ts)

print('chain first_arc arcs    L      pref count  hbar    spacing/hbar  maxdist/hbar  maxturn_deg  m_bps')
tot_c = tot_p = 0; worst = (0.0, None); worst_t = (0.0, None); sp_all = []
for ids in chains:
    path = vertex_path(ids)
    pts = V[path]; ts = hv[path]
    e = np.diff(pts, axis=0); seg = np.linalg.norm(e, axis=1)
    s = np.concatenate([[0.0], np.cumsum(seg)]); L = s[-1]
    if L <= 0: continue
    # fine sampling for the metric and the length weighted h
    samp = []
    for t in range(len(seg)):
        for u in np.linspace(0, 1, 33)[:-1]:
            samp.append((s[t] + u * seg[t], ts[t] + u * (ts[t + 1] - ts[t])))
    samp.append((L, ts[-1]))
    sx = np.array([p[0] for p in samp]); hx = np.array([p[1] for p in samp])
    _trap = getattr(np, "trapezoid", None) or np.trapz
    hbar = float(_trap(hx, sx) / L)
    dens = 1.0 / hx
    mu = np.concatenate([[0.0], np.cumsum(0.5 * (dens[1:] + dens[:-1]) * np.diff(sx))])
    pref, count = spans.get(ids[0], (None, None))
    n = int(count) if count else max(1, int(round(L / hbar)))
    targets = mu[-1] * np.arange(n + 1) / n
    bp_s = np.interp(targets, mu, sx)
    def at(x):
        return np.array([np.interp(x, s, pts[:, c]) for c in range(3)])
    turns = [np.degrees(np.arctan2(np.linalg.norm(np.cross(e[t - 1], e[t])), np.dot(e[t - 1], e[t]))) for t in range(1, len(e))]
    wd = 0.0; wa = 0.0
    for q in range(n):
        A, B = at(bp_s[q]), at(bp_s[q + 1]); d = B - A; dd = float(np.dot(d, d))
        for t in range(1, len(pts) - 1):
            if bp_s[q] + 1e-12 < s[t] < bp_s[q + 1] - 1e-12:
                w = 0.0 if dd == 0 else float(np.clip(np.dot(pts[t] - A, d) / dd, 0, 1))
                wd = max(wd, float(np.linalg.norm(pts[t] - (A + w * d))))
                wa = max(wa, turns[t - 1])
    spacing = (L / n) / hbar
    tot_c += n; tot_p += (int(pref) if pref else 0); sp_all.append(spacing)
    if wd / hbar > worst[0]: worst = (wd / hbar, ids[0])
    if wa > worst_t[0]: worst_t = (wa, ids[0])
    print(f'{ids[0]:>8} {len(ids):>4} {L:.4f} {str(pref):>5} {n:>5}  {hbar:.4f}  {spacing:10.3f}  {wd/hbar:10.4f}  {wa:10.2f}  {n}')
print(f'SUMMARY chains={len(chains)} sum_pref={tot_p} sum_count={tot_c} spacing/hbar range=[{min(sp_all):.3f},{max(sp_all):.3f}] '
      f'worst_maxdist/hbar={worst[0]:.4f} (chain {worst[1]}) worst_turn_passed={worst_t[0]:.2f} deg (chain {worst_t[1]})')
