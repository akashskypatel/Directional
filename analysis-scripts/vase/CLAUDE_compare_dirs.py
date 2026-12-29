#!/usr/bin/env python3
"""CLAUDE_compare_dirs.py DIR_A DIR_B   (scratch). Byte comparison of every out.* file that both run directories hold,
and of the RESULT line. Prints one line: SAME (identical files and results) or DIFF with the names that differ."""
import filecmp
import os
import sys

a, b = sys.argv[1], sys.argv[2]
def result(d):
    p = os.path.join(d, 'stdout.txt')
    if not os.path.exists(p):
        return 'MISSING'
    for line in open(p, errors='replace'):
        if line.startswith('RESULT'):
            return line.strip()
    return 'NO_RESULT'
names_a = sorted(n for n in os.listdir(a) if n.startswith('out.'))
names_b = sorted(n for n in os.listdir(b) if n.startswith('out.'))
diff = [n for n in sorted(set(names_a) | set(names_b)) if n not in names_a or n not in names_b or not filecmp.cmp(os.path.join(a, n), os.path.join(b, n), shallow=False)]
same_result = result(a) == result(b)
print(('SAME' if not diff and same_result else 'DIFF') + f' files={len(names_a)}/{len(names_b)} differing={diff} result_equal={same_result}')
