import sys, os, glob, itertools
sys.path.insert(0, os.path.dirname(__file__))
from inst import load, read_order, score, overlap
B = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
P = B + '/claude-v8/bat2/pool'
tags = ['f1', 'f2', 'f3', 'f4', 'g1', 'g2', 'r1', 'r2', 'r3', 'r4']
print('%-12s' % 'case' + ''.join('%8s' % t for t in tags) + '  bestF  bestR  r/f%  ovFF  ovFR')
tot = {}
for s in ['mirror7', 'sparse5', 'clu1']:
    for f in sorted(glob.glob(B + '/benchmarks/%s/t*.in' % s)):
        c = os.path.basename(f)[:-3]; I = load(f)
        od = {}; sc = {}
        for t in tags:
            fn = '%s/%s_%s_%s.out' % (P, s, c, t)
            if os.path.exists(fn):
                od[t] = read_order(fn); sc[t] = score(I, od[t])
        F = [t for t in od if t[0] in 'fg']; R = [t for t in od if t[0] == 'r']
        bf = max(sc[t] for t in F); br = max(sc[t] for t in R) if R else 0
        ff = [overlap(od[a], od[b]) for a, b in itertools.combinations([t for t in F if t[0] == 'f'], 2)]
        fr = [overlap(od[a], od[b]) for a in F for b in R]
        print('%-12s' % (s[:2] + c) + ''.join('%8.3f' % sc.get(t, 0) for t in tags) + ' %6.3f %6.3f %5.2f %5.2f %5.2f' % (bf, br, 100 * (br / bf - 1), sum(ff) / max(1, len(ff)), sum(fr) / max(1, len(fr))))
        for t in tags: tot.setdefault((s, t), 0); tot[(s, t)] += sc.get(t, 0)
for s in ['mirror7', 'sparse5', 'clu1']:
    print(s, ' '.join('%s=%.3f' % (t, tot[(s, t)]) for t in tags))
