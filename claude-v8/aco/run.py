#!/usr/bin/env python3
# run.py TAG [ENV=V ...] [--set m7|ho|all] [--seeds 1,2] [--bin bin/a1] : paired judge-budget runs (ROUTE_CLOCK 2.55, limit 4.75),
# A = frag/bin/k1clk, B = BIN with ENV, concurrently (2 procs); appends "inst seed A B" to res/TAG.txt; outputs deleted.
import sys, subprocess, os, statistics as st
R = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; D = R + '/claude-v8/aco'
M7 = [R + '/benchmarks/mirror7/%s.in' % t for t in 't01 t14 t03 t17 t18 t10'.split()]
HO = [R + '/claude-v8/retune/inst/%s.in' % t for t in 'd01_1 m08_1 h19_1'.split()] + [R + '/claude-v8/fam/inst/%s.in' % t for t in 'g06_1 s10_1 c06_1'.split()]
a = sys.argv[1:]; tag = a.pop(0); env = {}; sset = 'all'; seeds = ['1', '2']; binB = D + '/bin/a1'; binA = R + '/claude-v8/frag/bin/k1clk'
while a:
    x = a.pop(0)
    if x == '--set': sset = a.pop(0)
    elif x == '--seeds': seeds = a.pop(0).split(',')
    elif x == '--bin': binB = D + '/' + a.pop(0)
    elif x == '--binA': binA = D + '/' + a.pop(0)
    else: k, v = x.split('=', 1); env[k] = v
L = {'m7': M7, 'ho': HO, 'all': M7 + HO}[sset]
T = '/private/tmp/claude-501/s/186097679983/scratchpad/'
os.makedirs(D + '/res', exist_ok=True); res = D + '/res/%s.txt' % tag
def score(f, out):
    o = subprocess.run([R + '/bin/local_scorer', f, out], capture_output=True, text=True).stdout
    if 'valid: yes' not in o: return 0.0
    return float(o.split('points:')[1].split()[0])
for f in L:
    for sd in seeds:
        e = dict(os.environ, ROUTE_CLOCK='2.55', ROUTE_SEED=sd); eb = dict(e, **env)
        pa = subprocess.Popen([binA], stdin=open(f), stdout=open(T + tag + 'a.out', 'w'), stderr=subprocess.DEVNULL, env=e)
        pb = subprocess.Popen([binB], stdin=open(f), stdout=open(T + tag + 'b.out', 'w'), stderr=subprocess.DEVNULL, env=eb)
        pa.wait(); pb.wait()
        sa, sb = score(f, T + tag + 'a.out'), score(f, T + tag + 'b.out')
        os.remove(T + tag + 'a.out'); os.remove(T + tag + 'b.out')
        with open(res, 'a') as w: w.write('%s %s %.6f %.6f\n' % (os.path.basename(f), sd, sa, sb))
d = []; dm = []; dh = []
for ln in open(res):
    p = ln.split(); x, y = float(p[2]), float(p[3])
    if x > 0:
        v = 100 * (y / x - 1); d.append(v); (dm if p[0].startswith('t') else dh).append(v)
se = lambda z: st.stdev(z) / len(z) ** .5 if len(z) > 1 else 0
summ = '%s %s | N %d mean %+.4f%% se %.4f wins %d/%d | m7 %+.4f se %.4f | ho %+.4f se %.4f' % (
    tag, ' '.join('%s=%s' % kv for kv in env.items()), len(d), st.mean(d), se(d), sum(x > 0 for x in d), sum(x != 0 for x in d),
    st.mean(dm) if dm else 0, se(dm), st.mean(dh) if dh else 0, se(dh))
print(summ, flush=True)
with open(D + '/summary.txt', 'a') as w: w.write(summ + '\n')
