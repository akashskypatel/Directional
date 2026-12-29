import re, sys
obj, log = sys.argv[1], sys.argv[2]
V = []
for line in open(obj):
    if line.startswith('v '):
        V.append([float(x) for x in line.split()[1:4]])
def point(text):
    m = re.match(r'(\d+)-(\d+)@([0-9.e+-]+)', text)
    if not m:
        return None
    a, b, t = int(m.group(1)), int(m.group(2)), float(m.group(3))
    pa, pb = V[a], V[b]
    return [(1 - t) * pa[k] + t * pb[k] for k in range(3)]
def fmt(p):
    return '(%.4f, %.4f, %.4f)' % tuple(p) if p else '?'
seen = set()
traces = {}
for line in open(log, errors='replace'):
    if 'CLAUDE_TRIAL_TRACE_GEOMETRY' in line:
        cur = int(re.search(r'trace=(\d+)', line).group(1))
        if cur in seen:
            cur = None
            continue
        seen.add(cur)
        traces[cur] = []
        print('== trace %d' % cur, line.strip().split('trace=')[1])
        active = cur
    elif line.lstrip().startswith(('seg=', 'terminal')) and 'active' in dir() and active is not None:
        s = line.strip()
        print('   ' + s[:150])
        for key in re.findall(r'(?:entry|slideStart|slideEnd|terminalPoint)=(\d+-\d+@[0-9.e+-]+)', s):
            print('      %s -> %s' % (key, fmt(point(key))))
    elif 'CLAUDE_TRIAL_MIXED_MISSING ' in line:
        active = None
