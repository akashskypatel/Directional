#!/usr/bin/env python3
# CLAUDE_iv_summary.py [RUNS_DIR] (scratch, round 17 task 2). For each runs/iv/<tag>/: RESULT and refusal, then one
# balance block per producer attempt (PROBE_RECEIPT starts a block): rim spans (chain fronts plus mandatory singles),
# rim divisions (preferred and solved sums), trace spans, predicted quads from the stage=after side sums
# (a*b per region, opposite sides checked equal), regions without sides, unbalanced regions, IVRUN runs.
import os
import re
import sys

RUNS = sys.argv[1] if len(sys.argv) > 1 else '/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region/runs/iv'
SIDE_RE = re.compile(r'SIDE_SUMS stage=(\w+) region=(\d+) walk=(\d+) uses=(\w+) corner_sides=(\w+)(?: side_len_sum=(\S+) agree=(\w+)| sides=none)')
PROBE_SPAN_RE = re.compile(r'PROBE_SPAN first=(\d+) pref=(\d+) count=(\d+)')


def read(path):
    try:
        with open(path) as fh:
            return fh.read().splitlines()
    except OSError:
        return []


def blocks_from(err_lines):
    blocks = []
    current = None
    chain_fronts, singles, runs = [], [], []
    for line in err_lines:
        if line.startswith('CHAIN_ARCS'):
            ids = line.split('ids=')[1].strip().rstrip(',').split(',')
            chain_fronts.append(int(ids[0]))
        elif line.startswith('CHAIN_SINGLE'):
            singles.append(int(line.split('first=')[1]))
        elif line.startswith('IVRUN'):
            m = re.search(r'n=(\d+) length=\S+ wanted_mean=\S+ length_over_wanted=(\S+)', line)
            runs.append((int(m.group(1)), float(m.group(2))))
        elif line.startswith('PROBE_RECEIPT'):
            current = {'receipt': line, 'spans': [], 'sides': {}, 'chain_fronts': list(chain_fronts),
                       'singles': list(singles), 'runs': list(runs)}
            blocks.append(current)
            chain_fronts, singles, runs = [], [], []
        elif current is not None and line.startswith('PROBE_SPAN'):
            m = PROBE_SPAN_RE.match(line)
            if m:
                current['spans'].append((int(m.group(1)), int(m.group(2)), int(m.group(3))))
        elif current is not None and line.startswith('SIDE_SUMS stage=after'):
            m = SIDE_RE.match(line)
            if m and m.group(6):
                current['sides'][int(m.group(2))] = m.group(6)
            elif m:
                current['sides'][int(m.group(2))] = None
    return blocks


def summarize(tag, path):
    stdout = read(os.path.join(path, 'stdout.txt'))
    stderr = read(os.path.join(path, 'stderr.txt'))
    rc = read(os.path.join(path, 'rc.txt'))
    result = [l for l in stdout if l.startswith('RESULT')]
    failures = [l for l in stdout if l.startswith('COMPLETION_FAILURE') or l.startswith('DIAG')]
    print(f'== {tag} {" ".join(rc)} {result[0] if result else "RESULT missing"}')
    for line in failures:
        print('   ' + line)
    blocks = blocks_from(stderr)
    if not blocks:
        print('   no balance block (no PROBE_RECEIPT)')
    for k, block in enumerate(blocks):
        rim_set = set(block['chain_fronts']) | set(block['singles'])
        rim = [(p, c) for f, p, c in block['spans'] if f in rim_set]
        trace = [(p, c) for f, p, c in block['spans'] if f not in rim_set]
        rim_pref = sum(p for p, _ in rim)
        rim_solved = sum(c for _, c in rim)
        quads = 0
        no_sides, unbalanced = [], []
        for region in sorted(block['sides']):
            text = block['sides'][region]
            if text is None:
                no_sides.append(region)
                continue
            parts = [tuple(int(x) for x in t.split(':')) for t in text.split(',')]
            if len(parts) != 4:
                unbalanced.append(region)
                continue
            (_, s0), (_, s1), (_, s2), (_, s3) = parts
            if s0 != s2 or s1 != s3:
                unbalanced.append(region)
                continue
            quads += s0 * s1
        regions_seen = len(block['sides'])
        print(f'   block {k}: {block["receipt"]}')
        print(f'     rim_spans={len(rim)} chains={len(block["chain_fronts"])} singles={len(block["singles"])} '
              f'rim_pref_sum={rim_pref} rim_solved_sum={rim_solved} trace_spans={len(trace)} '
              f'ivruns={len(block["runs"])} runs_length_over_wanted={[round(x[1], 3) for x in block["runs"]]}')
        print(f'     predicted_quads_from_balanced_sides={quads} regions_seen={regions_seen} '
              f'regions_without_sides={no_sides} unbalanced_regions={unbalanced}')


def main():
    if not os.path.isdir(RUNS):
        print('no runs dir')
        return
    for tag in sorted(os.listdir(RUNS)):
        path = os.path.join(RUNS, tag)
        if os.path.isdir(path):
            summarize(tag, path)


if __name__ == '__main__':
    main()
