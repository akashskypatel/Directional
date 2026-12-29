# CLAUDE_r4_compare.py ROOT (scratch, R4). For each control name under ROOT/runs/r4ctl: byte comparison of every out.* file
# between the variants off and on, and between ref and off. Prints one line per name and comparison, then a summary.
import filecmp, os, re, sys
root = sys.argv[1]
names = sorted(d for d in os.listdir(root) if os.path.isdir(os.path.join(root, d)))
def files(d):
    return sorted(f for f in os.listdir(d) if f.startswith('out.')) if os.path.isdir(d) else []
def status(d):
    try:
        text = open(os.path.join(d, 'stdout.txt'), errors='replace').read()
    except OSError:
        return 'NO_RUN'
    m = re.search(r'^RESULT (.*)$', text, re.M)
    return m.group(1)[:90] if m else 'NO_RESULT_LINE'
def same(a, b):
    fa, fb = files(a), files(b)
    if not fa and not fb:
        return 'NO_FILES'
    if fa != fb:
        return 'FILESET_DIFF %s vs %s' % (','.join(fa), ','.join(fb))
    bad = [f for f in fa if not filecmp.cmp(os.path.join(a, f), os.path.join(b, f), shallow=False)]
    return 'IDENTICAL %d files' % len(fa) if not bad else 'DIFFER ' + ','.join(bad)
summary = {'off_on_identical': 0, 'off_on_total': 0, 'ref_off_identical': 0, 'ref_off_total': 0}
for name in names:
    base = os.path.join(root, name)
    off, on, ref = (os.path.join(base, v) for v in ('off', 'on', 'ref'))
    print('%s off: %s' % (name, status(off)))
    print('%s on : %s' % (name, status(on)))
    r_on = same(off, on)
    summary['off_on_total'] += 1
    summary['off_on_identical'] += r_on.startswith('IDENTICAL')
    print('%s off-vs-on: %s' % (name, r_on))
    if os.path.isdir(ref):
        r_ref = same(ref, off)
        summary['ref_off_total'] += 1
        summary['ref_off_identical'] += r_ref.startswith('IDENTICAL')
        print('%s ref-vs-off: %s' % (name, r_ref))
print('SUMMARY off_on %(off_on_identical)d/%(off_on_total)d identical; ref_off %(ref_off_identical)d/%(ref_off_total)d identical' % summary)
