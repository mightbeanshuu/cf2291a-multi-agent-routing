# cmp.py TAG... : per-test mean score vs champion mean (champ.txt), % ; uses res.txt
import sys, collections
ch = collections.defaultdict(list)
for l in open('champ.txt'):
    _, t, s, v = l.split(); ch[t].append(float(v))
rs = collections.defaultdict(lambda: collections.defaultdict(list))
for l in open('res.txt'):
    f = l.split()
    if len(f) < 5: continue
    rs[f[0]][f[3]].append(float(f[4]))
tests = ['t01', 't14', 't03', 't17', 't18', 't10']
for tag in sys.argv[1:]:
    out = []; tot = []
    for t in tests:
        if t in rs[tag] and rs[tag][t]:
            m = sum(rs[tag][t]) / len(rs[tag][t]); c = sum(ch[t]) / len(ch[t]); d = 100 * (m / c - 1); tot.append(d)
            out.append('%s %+.2f' % (t, d))
    print('%-12s %s | mean %+.3f  within.3: %d' % (tag, '  '.join(out), sum(tot) / max(1, len(tot)), sum(1 for d in tot if d > -.3)))
