#!/usr/bin/env python3
# CLAUDE_iv_rimdist.py OUT_OBJ SOURCE (.off|.obj) (scratch, round 17 task 2).
# Prints one CLAUDE_IV_RIMDIST line: output boundary vs source rim, both directions (absolute and as a fraction of the
# source bounding-box diagonal), and one CLAUDE_IV_ASPECT line: quad edge-length ratio (max/min) statistics.
import math
import sys
from collections import Counter


def read_obj(path):
    V, F = [], []
    with open(path) as fh:
        for line in fh:
            p = line.split()
            if not p:
                continue
            if p[0] == 'v':
                V.append(tuple(float(x) for x in p[1:4]))
            elif p[0] == 'f':
                F.append([int(t.split('/')[0]) - 1 for t in p[1:]])
    return V, F


def read_off(path):
    with open(path) as fh:
        tokens = fh.read().split()
    assert tokens[0] == 'OFF', 'not OFF'
    nv, nf = int(tokens[1]), int(tokens[2])
    pos = 4
    V = [tuple(float(x) for x in tokens[pos + 3 * i: pos + 3 * i + 3]) for i in range(nv)]
    pos += 3 * nv
    F = []
    for _ in range(nf):
        k = int(tokens[pos])
        F.append([int(x) for x in tokens[pos + 1: pos + 1 + k]])
        pos += 1 + k
    return V, F


def read_mesh(path):
    return read_obj(path) if path.endswith('.obj') else read_off(path)


def boundary_edges(faces):
    count = Counter()
    for f in faces:
        for i in range(len(f)):
            a, b = f[i], f[(i + 1) % len(f)]
            count[(min(a, b), max(a, b))] += 1
    return [e for e, c in count.items() if c == 1]


def seg_dist(p, a, b):
    d = [b[k] - a[k] for k in range(3)]
    L = sum(x * x for x in d)
    t = 0.0 if L == 0.0 else max(0.0, min(1.0, sum((p[k] - a[k]) * d[k] for k in range(3)) / L))
    q = [a[k] + t * d[k] for k in range(3)]
    return math.dist(p, q)


def directed_max(points, segments):
    worst = 0.0
    for p in points:
        worst = max(worst, min(seg_dist(p, a, b) for a, b in segments))
    return worst


def main(out_path, src_path):
    OV, OF = read_obj(out_path)
    SV, SF = read_mesh(src_path)
    src_rim = boundary_edges(SF)
    out_bnd = boundary_edges(OF)
    src_pts = sorted({i for e in src_rim for i in e})
    out_pts = sorted({i for e in out_bnd for i in e})
    out_seg = [(OV[a], OV[b]) for a, b in out_bnd]
    src_seg = [(SV[a], SV[b]) for a, b in src_rim]
    d_out_to_src = directed_max([OV[i] for i in out_pts], src_seg)
    d_src_to_out = directed_max([SV[i] for i in src_pts], out_seg)
    lo = [min(v[k] for v in SV) for k in range(3)]
    hi = [max(v[k] for v in SV) for k in range(3)]
    diag = math.dist(lo, hi)
    print(f"CLAUDE_IV_RIMDIST out={out_path.split('/')[-1]} src_rim_edges={len(src_rim)} out_boundary_edges={len(out_bnd)} "
          f"out_to_src={d_out_to_src:.6g} src_to_out={d_src_to_out:.6g} "
          f"out_to_src_over_diag={d_out_to_src / diag:.6g} src_to_out_over_diag={d_src_to_out / diag:.6g} diag={diag:.6g}")
    ratios = []
    degenerate = 0
    for f in OF:
        if len(f) != 4:
            continue
        e = [math.dist(OV[f[i]], OV[f[(i + 1) % 4]]) for i in range(4)]
        lo_e = min(e)
        if lo_e == 0.0:
            degenerate += 1
            continue
        ratios.append(max(e) / lo_e)
    ratios.sort()
    if ratios:
        p99 = ratios[min(len(ratios) - 1, int(0.99 * len(ratios)))]
        print(f"CLAUDE_IV_ASPECT quads={len(ratios)} degenerate_edges={degenerate} max={ratios[-1]:.6g} "
              f"p99={p99:.6g} median={ratios[len(ratios) // 2]:.6g}")
    else:
        print(f"CLAUDE_IV_ASPECT quads=0 degenerate_edges={degenerate}")


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
