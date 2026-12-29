import sys, math
def load(p):
    V, F = [], []
    for line in open(p):
        t = line.split()
        if not t: continue
        if t[0] == 'v': V.append(tuple(map(float, t[1:4])))
        elif t[0] == 'f': F.append(tuple(int(x.split('/')[0]) - 1 for x in t[1:]))
    return V, F
qV, qF = load(sys.argv[1])
sV, _ = load(sys.argv[2])
edges = {}
for f in qF:
    for k in range(4):
        a, b = f[k], f[(k + 1) % 4]
        edges[tuple(sorted((a, b)))] = 1
def L(a, b): return math.dist(qV[a], qV[b])
ls = sorted(((L(a, b), a, b) for a, b in edges), key=lambda x: x[0])
print("edges", len(ls), "shortest 8:")
for l, a, b in ls[:8]:
    # nearest source vertices to the midpoint
    m = [(qV[a][i] + qV[b][i]) / 2 for i in range(3)]
    near = sorted(range(len(sV)), key=lambda s: math.dist(sV[s], m))[:2]
    print("  len=%.3e a=%d b=%d mid=(%.3f,%.3f,%.3f) nearest_source=%s" % (l, a, b, *m, [(s, round(math.dist(sV[s], m), 4)) for s in near]))
n_small = sum(1 for l, _, _ in ls if l < 0.01)
print("edges shorter than 0.01:", n_small, " shorter than 0.05:", sum(1 for l, _, _ in ls if l < 0.05))
