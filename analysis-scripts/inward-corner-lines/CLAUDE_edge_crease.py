import sys, math
import numpy as np
path = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial_data/genus_two.obj"
V, F = [], []
for line in open(path):
    parts = line.split()
    if not parts: continue
    if parts[0] == 'v': V.append([float(x) for x in parts[1:4]])
    elif parts[0] == 'f': F.append([int(x.split('/')[0]) - 1 for x in parts[1:4]])
V = np.array(V); F = np.array(F)
def normal(f):
    a, b, c = V[f[0]], V[f[1]], V[f[2]]
    n = np.cross(b - a, c - a); return n / np.linalg.norm(n)
def faces_of_edge(a, b):
    return [i for i, f in enumerate(F) if a in f and b in f]
cases = {"32": [(32,41),(11,31),(32,33)], "35": [(35,44),(16,34)], "38": [(36,38),(25,26)],
         "40": [(39,40),(28,29)], "44": [(44,47),(28,35)], "49": [(49,50),(50,61)]}
for corner, edges in cases.items():
    for a, b in edges:
        fs = faces_of_edge(a, b)
        if len(fs) == 2:
            c = float(np.clip(np.dot(normal(F[fs[0]]), normal(F[fs[1]])), -1, 1))
            print(f"corner {corner} edge {a}-{b} faces {fs} dihedral_deg={math.degrees(math.acos(c)):.1f}")
        else:
            print(f"corner {corner} edge {a}-{b} faces {fs} (not interior, count {len(fs)})")
