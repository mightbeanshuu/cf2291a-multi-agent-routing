#!/usr/bin/env python3
# port3.py IN OUT : behaviour-neutral identifier renames to fit 65535 B after short.py (backward/positions/found/minRank -> fresh names, uint32_t -> U4 typedef)
import re, sys
s = open(sys.argv[1]).read()
ren = {'backward': 'Kq1', 'positions': 'Kq2', 'found': 'Kq3', 'minRank': 'Kq4'}
for a, b in ren.items():
    assert not re.search(r'\b%s\b' % b, s)
    s = re.sub(r'\b%s\b' % a, b, s)
assert not re.search(r'\bU4\b', s)
s = re.sub(r'\buint32_t\b', 'U4', s)
# typedef right after the last #include line
lines = s.split('\n'); k = max(i for i, l in enumerate(lines) if l.startswith('#include'))
lines.insert(k + 1, 'typedef uint32_t U4;')
open(sys.argv[2], 'w').write('\n'.join(lines))
