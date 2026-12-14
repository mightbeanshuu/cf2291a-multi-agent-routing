#!/usr/bin/env python3
# curve.py CLOCK TESTS ENV... : per-round beam scores (ACO_V=1) of bin/a1, seed 1; prints % of each round's beam vs round 0
# and the running best; 2 procs (one per test at a time, configs given via ';'-separated env groups in CFG env var).
import sys, subprocess, os, concurrent.futures as cf
R = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; D = R + '/claude-v8/aco'
clk, tests = sys.argv[1], sys.argv[2].split(','); cfgs = [c.split() for c in sys.argv[3].split(';')]
def path(t):
    for p in (R + '/benchmarks/mirror7/', R + '/claude-v8/retune/inst/', R + '/claude-v8/fam/inst/'):
        if os.path.exists(p + t + '.in'): return p + t + '.in'
def one(t, cfg):
    e = dict(os.environ, ROUTE_CLOCK=clk, ROUTE_SEED='1', ACO_V='1', **dict(x.split('=') for x in cfg))
    p = subprocess.run([D + '/bin/a1'], stdin=open(path(t)), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True, env=e)
    rows = [l.split() for l in p.stderr.split('\n') if l.startswith('ACO rd')]
    return [(int(r[2]), float(r[6]), float(r[10]), float(r[12])) for r in rows]  # rd, wavg, sc, best
jobs = [(t, c) for t in tests for c in cfgs]
with cf.ThreadPoolExecutor(2) as ex:
    outs = list(ex.map(lambda j: one(*j), jobs))
for (t, c), rows in zip(jobs, outs):
    if not rows: print(t, ' '.join(c), 'no rows'); continue
    b0 = rows[0][3]
    print('%s %-40s' % (t, ' '.join(c)), ' '.join('r%d:w%d %+.3f/%+.3f' % (r[0], r[1], 100 * (r[2] / b0 - 1), 100 * (r[3] / b0 - 1)) for r in rows), flush=True)
