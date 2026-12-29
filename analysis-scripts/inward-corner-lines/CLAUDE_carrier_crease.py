import math, re, sys
import numpy as np
path = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial_data/genus_two.obj"
launch = sys.argv[1]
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
crease_count = 0; rows = 0
for line in open(launch):
    m = re.search(r'singularity=(\d+) sourceVertex=(\d+) localSlot=(\d+) branch=(\d+) carrier=(\d+)-(\d+)', line)
    if not m: continue
    rows += 1
    v, a, b = int(m.group(2)), int(m.group(5)), int(m.group(6))
    fs = [i for i, f in enumerate(F) if a in f and b in f]
    if len(fs) != 2:
        print(f"vertex {v} carrier {a}-{b} faces={len(fs)}"); continue
    c = float(np.clip(np.dot(normal(F[fs[0]]), normal(F[fs[1]])), -1, 1))
    d = math.degrees(math.acos(c))
    if d > 45: crease_count += 1
    print(f"vertex {v} slot {m.group(3)} carrier {a}-{b} dihedral_deg={d:.1f}")
print(f"ports={rows} creaseCarriers={crease_count}")
