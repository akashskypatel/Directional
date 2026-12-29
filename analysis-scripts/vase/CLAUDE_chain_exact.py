#!/usr/bin/env python3
"""CLAUDE_chain_exact.py MESH.off TARGET_DUMP CHAIN_STDERR [param_convention]  (scratch; derived from producer output).
Reads the producer's chained spans: support pieces (PROBE_PIECE, endpoints V<id> or E<a>-<b>:<num>/<den> exact edge
parameter or F) and breakpoints (PROBE_BP: piece index + exact local fraction), PROBE_SPAN pref/count, CHAIN_ARCS.
Metric: (A) affine rho=1/h per piece (length*(rho_s+rho_e)/2); (B) integral of 1/h with h linear on the piece.
Checks which reproduces round_even(metric) == producer preferred count. Then, with the producer's breakpoints:
metric placement error, chord distance of the polyline to each quad edge (absolute, / local h), and the largest turn passed."""
import re
import sys
from collections import defaultdict
from fractions import Fraction
import math
import numpy as np

if sys.argv[1].endswith('.obj'):
    V = np.array([[float(x) for x in line.split()[1:4]] for line in open(sys.argv[1]) if line.startswith('v ')])
else:
    off = open(sys.argv[1]).read().split()
    nv = int(off[1]); V = np.array([float(x) for x in off[4:4 + 3 * nv]]).reshape(nv, 3)
T = np.loadtxt(sys.argv[2])[:, 0]
assert len(T) == len(V), f'target lines {len(T)} != mesh vertices {len(V)}'
convention = sys.argv[4] if len(sys.argv) > 4 else 't'   # 't': point = a + t(b-a) for E-point; '1-t': point = a + (1-t)(b-a)
pieces = {}; bps = defaultdict(dict); pref = {}; cnt = {}; chains = []; kind = {}
for line in open(sys.argv[3], errors='replace'):
    m = re.match(r'PROBE_PIECE first=(\d+) k=(\d+) a=(\S+) b=(\S+)', line)
    if m: pieces.setdefault((int(m.group(1)), int(m.group(2))), (m.group(3), m.group(4)))
    m = re.match(r'PROBE  arc region=\d+ run=\d+ arc=(\d+) kind=(\w)', line)
    if m: kind.setdefault(int(m.group(1)), m.group(2))
    m = re.match(r'PROBE_BP first=(\d+) ord=(\d+) piece=(\d+) num=(\S+) den=(\S+)', line)
    if m: bps[int(m.group(1))].setdefault(int(m.group(2)), (int(m.group(3)), Fraction(int(m.group(4)), int(m.group(5)))))
    m = re.match(r'PROBE_SPAN first=(\d+) pref=(\S+) count=(\S+)', line)
    if m: pref[int(m.group(1))] = int(m.group(2)); cnt[int(m.group(1))] = int(m.group(3))
    m = re.match(r'CHAIN_ARCS n=(\d+) ids=(.*)', line)
    if m:
        ids = [int(x) for x in m.group(2).strip().strip(',').split(',') if x != '']
        if ids and ids not in chains: chains.append(ids)

class Unsupported(Exception):
    pass


def point_of(desc):
    """returns (xyz, rho_start_value, target_value, param) where the descriptor gives an exact point along an edge."""
    if desc.startswith('V'):
        v = int(desc[1:]); return V[v], 1.0 / T[v], T[v], None
    if desc.startswith('E'):
        key, par = desc[1:].split(':'); a, b = (int(x) for x in key.split('-'))
        t = Fraction(int(par.split('/')[0]), int(par.split('/')[1]))
        if convention == '1-t': t = 1 - t
        tf = float(t)
        return V[a] + tf * (V[b] - V[a]), None, None, (a, b, tf)
    raise Unsupported(desc)

def piece_geom(arc):
    rows = []
    k = 0
    while (arc, k) in pieces:
        a, b = pieces[(arc, k)]
        rows.append((a, b)); k += 1
    return rows

def endpoint_rho_target(desc, cache):
    if desc.startswith('V'):
        v = int(desc[1:]); return 1.0 / T[v], T[v]
    key, par = desc[1:].split(':'); a, b = (int(x) for x in key.split('-'))
    t = Fraction(int(par.split('/')[0]), int(par.split('/')[1]))
    if convention == '1-t': t = 1 - t
    tf = float(t)
    ra, ha = 1.0 / T[a], T[a]; rb, hb = 1.0 / T[b], T[b]
    return ra + tf * (rb - ra), ha + tf * (hb - ha)

if not chains:
    chains = [[arc] for arc in sorted(pref)]
print('first m  pref  roundA roundB  n_prod  L        M_A     M_A/n   chord_abs   /h_loc   turn_passed  bp_metric_err(/(M/n))')
ok_counts = []; skipped = 0; skip_pref = 0; skip_cnt = 0; sum_pref = 0; sum_cnt = 0; sum_M = 0.0
by_kind = defaultdict(lambda: [0, 0, 0, 0.0, 0, 1e9, 0.0])
for ids in chains:
    arc = ids[0]
    if arc not in pref or arc not in cnt: continue
    pcs = piece_geom(arc)
    if not pcs: continue
    try:
        for a_desc, b_desc in pcs:
            point_of(a_desc); point_of(b_desc)
    except Unsupported:
        skipped += 1
        skip_pref += pref[arc]; skip_cnt += cnt[arc]
        continue
    pts = []; rhoS = []; hS = []; ellS = []
    total_len = 0.0; MA = 0.0; MB = 0.0
    S = [0.0]; poly = []
    prev_end = None; bad = 0
    for a_desc, b_desc in pcs:
        pa, _, _, _ = point_of(a_desc); pb, _, _, _ = point_of(b_desc)
        ra, ha = endpoint_rho_target(a_desc, None); rb, hb = endpoint_rho_target(b_desc, None)
        ell = float(np.linalg.norm(pb - pa))
        MA += ell * (ra + rb) / 2.0
        if abs(hb - ha) > 1e-15 * max(ha, hb) and ha > 0 and hb > 0:
            MB += ell * math.log(hb / ha) / (hb - ha)
        else:
            MB += ell / max(ha, 1e-300)
        if prev_end is not None and np.linalg.norm(prev_end - pa) > 1e-9:
            bad += 1
        if not poly: poly.append(pa)
        poly.append(pb); prev_end = pb
        total_len += ell; S.append(total_len)
        pts.append((pa, pb, ra, rb, ha, hb, ell))
    P = np.array(poly); Sx = np.array(S)
    n = cnt[arc]; p = pref[arc]
    rA = max(1, int(round(MA))); rB = max(1, int(round(MB)))
    okA = 'A' if rA == p else '-'; okB = 'B' if rB == p else '-'
    ok_counts.append((rA == p, rB == p)); sum_pref += p; sum_cnt += n; sum_M += MA
    g = by_kind[kind.get(arc, '?')]; g[0] += 1; g[1] += p; g[2] += n; g[3] += MA; g[4] += abs(n - p); g[5] = min(g[5], MA); g[6] = max(g[6], MA)
    # producer breakpoints: position in arc length and metric
    bp = bps.get(arc, {})
    row = f'{arc:>5} {len(pcs):>2} {p:>4} {rA:>5} {rB:>5}  {n:>6}  {total_len:8.4f} {MA:8.3f} {MA / max(n,1):7.3f}'
    if len(bp) != n + 1:
        print(row + f'  (breakpoints {len(bp)} != n+1; skipped) bad_joins={bad}'); continue
    s_bp = []; m_bp = []
    cum_metric = [0.0]
    for (pa, pb, ra, rb, ha, hb, ell) in pts: cum_metric.append(cum_metric[-1] + ell * (ra + rb) / 2.0)
    for k in range(n + 1):
        piece, f = bp[k]
        pa, pb, ra, rb, ha, hb, ell = pts[piece]
        s_bp.append(Sx[piece] + float(f) * ell)
        m_bp.append(cum_metric[piece] + ell * (ra * float(f) + (rb - ra) * float(f) ** 2 / 2.0))
    s_bp = np.array(s_bp); m_bp = np.array(m_bp)
    unit = MA / max(n, 1)
    metric_err = float(np.max(np.abs(m_bp - unit * np.arange(n + 1)))) / unit if unit > 0 else float('nan')
    # chord deviation and turns passed
    wd = 0.0; wh = 1.0; wt = 0.0
    turns = np.zeros(len(P))
    for t in range(1, len(P) - 1):
        ua = P[t] - P[t - 1]; ub = P[t + 1] - P[t]
        na = np.linalg.norm(ua); nb = np.linalg.norm(ub)
        turns[t] = 0.0 if na == 0 or nb == 0 else math.degrees(math.atan2(np.linalg.norm(np.cross(ua, ub)), float(np.dot(ua, ub))))
    # local target at each polyline vertex: vertices of pieces (V) or endpoint targets
    hv = []
    for idx, (pa, pb, ra, rb, ha, hb, ell) in enumerate(pts):
        if idx == 0: hv.append(ha)
        hv.append(hb)
    hv = np.array(hv)
    for q in range(n):
        s0, s1 = s_bp[q], s_bp[q + 1]
        A = np.array([np.interp(s0, Sx, P[:, c]) for c in range(3)]); B = np.array([np.interp(s1, Sx, P[:, c]) for c in range(3)])
        d = B - A; dd = float(np.dot(d, d))
        for t in range(1, len(P) - 1):
            if s0 + 1e-12 < Sx[t] < s1 - 1e-12:
                w = 0.0 if dd == 0 else float(np.clip(np.dot(P[t] - A, d) / dd, 0, 1))
                dist = float(np.linalg.norm(P[t] - (A + w * d)))
                if dist > wd: wd = dist; wh = hv[t]
                wt = max(wt, turns[t])
    print(row + f' {wd:11.5f}  {wd / wh:7.4f}  {wt:9.2f}  {metric_err:10.3f}  bad_joins={bad}')
print(f'TOTALS evaluated_spans={len(ok_counts)} sum_pref={sum_pref} sum_count={sum_cnt} sum_metric={sum_M:.3f} | skipped_face_endpoint_spans={skipped} skipped_pref={skip_pref} skipped_count={skip_cnt}')
for kk, g in sorted(by_kind.items()):
    print(f'KIND {kk} evaluated_spans={g[0]} sum_pref={g[1]} sum_count={g[2]} sum_metric={g[3]:.3f} sum_abs_dev={g[4]} metric_min={g[5]:.4f} metric_max={g[6]:.4f}')
print(f'SUMMARY spans_checked={len(ok_counts)} roundA_matches_pref={sum(1 for a,b in ok_counts if a)} roundB_matches_pref={sum(1 for a,b in ok_counts if b)} '
      f'convention={convention}')
