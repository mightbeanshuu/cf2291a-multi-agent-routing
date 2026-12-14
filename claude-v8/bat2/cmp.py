"""cmp.py JOBSFILE [-v] : jobs lines 'SET CASE START OUT SECONDS SEED' (poljob.sh). Scores OUT files against v14s4 pool f<seed> per family,
plus overlap (share of adjacent pairs shared) with v14s4 f1."""
import sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from inst import load, read_order, score, overlap
B = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
D = B + '/claude-v8/bat2/'
fam = collections.defaultdict(lambda: [0, 0, 0, [], 0])
cache = {}
verbose = '-v' in sys.argv
for L in open(sys.argv[1]):
    s, c, st, outf, sec, seed = L.split()[:6]
    if (s, c) not in cache: cache[(s, c)] = load(B + '/benchmarks/%s/%s.in' % (s, c))
    I = cache[(s, c)]
    v = score(I, read_order(D + 'pool/%s_%s_f%s.out' % (s, c, seed)))
    p = read_order(D + outf) if os.path.exists(D + outf) else []
    b = score(I, p) if len(p) == I.n else 0
    a = score(I, read_order(D + st)) if os.path.exists(D + st) else 0
    ov = overlap(p, read_order(D + 'pool/%s_%s_f1.out' % (s, c))) if b else 0
    F = fam[s]; F[0] += b; F[1] += v; F[2] += 1; F[3].append(ov); F[4] += a
    if verbose: print('%-8s %s seed %s start %.3f out %.4f v14s4 %.4f  %+.2f%%  overlap %.2f' % (s, c, seed, a, b, v, 100 * (b / v - 1) if v else 0, ov))
for s, F in fam.items():
    print('%-8s method %.3f v14s4 %.3f (%+.3f%%) runs=%d start-sum %.2f mean overlap %.2f' % (s, F[0], F[1], 100 * (F[0] / F[1] - 1), F[2], F[4], sum(F[3]) / len(F[3])))
