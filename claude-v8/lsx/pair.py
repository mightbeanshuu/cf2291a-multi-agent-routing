# pair.py A B [resfile] : paired % deltas of A vs B per family
import sys, collections, statistics as st
A, Bn = sys.argv[1], sys.argv[2]
rf = sys.argv[3] if len(sys.argv) > 3 else '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/lsx/res.txt'
FAM = {}
for k, ids in {'dense': [1, 2, 11, 14, 15, 24], 'windowed': [3, 4, 9, 16, 17, 22], 'precedence': [5, 8, 12, 18, 21, 25],
               'clustered': [6, 19], 'sparse': [10, 23], 'lowsyn': [13], 'small': [7, 20]}.items():
    for i in ids: FAM['t%02d' % i] = k
def fam(st_, nm):
    if nm in FAM and st_.startswith('mirror'): return FAM[nm]
    if st_ == 'tune' and ('t' + nm[1:]) in FAM: return FAM['t' + nm[1:]]
    p = nm.split('_')[0]
    if p[0] in 'cgk' or p in ('h06',): return 'clustered'
    if p[0] == 's': return 'sparse'
    if p[0] in 'ab': return 'dense'
    if p[0] == 'w': return 'windowed'
    if p[0] == 'p': return 'precedence'
    return st_ + ':' + p
d = collections.defaultdict(dict)
for l in open(rf):
    p = l.split()
    if len(p) >= 5: d[(p[2], p[3], p[1])][p[0]] = float(p[4])
fm = collections.defaultdict(list)
for (s_, nm, sd), v in sorted(d.items()):
    if A in v and Bn in v and v[Bn] > 0:
        fm[fam(s_, nm)].append((nm, sd, 100 * (v[A] / v[Bn] - 1)))
allr = []
for f in sorted(fm):
    r = [x[2] for x in fm[f]]; allr += r
    print('%-11s n %2d mean %+.3f%% se %.3f wins %d/%d' % (f, len(r), st.mean(r), (st.stdev(r) / len(r) ** .5 if len(r) > 1 else 0),
          sum(x > 0 for x in r), len(r)))
if allr: print('ALL n %d mean %+.3f%%' % (len(allr), st.mean(allr)))
