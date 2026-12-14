#!/usr/bin/env python3
# jb.py RES LIST BIN_A BIN_B [seeds] [ENV=V for B ...] : judge-equivalent paired runs (limit 4.75, ROUTE_CLOCK=2.55),
# A and B concurrently (2 procs), scored by bin/local_scorer; appends "inst seed scoreA scoreB" to RES; prints summary.
import sys, subprocess, os, statistics as st
R = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
res, lst, A, B = sys.argv[1:5]; rest = sys.argv[5:]
seeds = rest[0].split(',') if rest and '=' not in rest[0] else ['1', '2']
envB = dict(x.split('=', 1) for x in rest if '=' in x)
T = '/private/tmp/claude-501/s/186097679983/scratchpad/'
def score(f, out):
    o = subprocess.run([R+'/bin/local_scorer', f, out], capture_output=True, text=True).stdout
    if 'valid: yes' not in o: return 0.0
    return float(o.split('points:')[1].split()[0])
for f in open(lst).read().split():
    for sd in seeds:
        e = dict(os.environ, ROUTE_CLOCK='2.55', ROUTE_SEED=sd)
        eb = dict(e, **envB)
        pa = subprocess.Popen([A], stdin=open(f), stdout=open(T+'a.out', 'w'), stderr=subprocess.DEVNULL, env=e)
        pb = subprocess.Popen([B], stdin=open(f), stdout=open(T+'b.out', 'w'), stderr=subprocess.DEVNULL, env=eb)
        pa.wait(); pb.wait()
        sa, sb = score(f, T+'a.out'), score(f, T+'b.out')
        with open(res, 'a') as w: w.write('%s %s %.6f %.6f\n' % (os.path.basename(f), sd, sa, sb))
        print(os.path.basename(f), sd, '%.4f %.4f %+.3f%%' % (sa, sb, 100*(sb/sa-1) if sa > 0 else 0), flush=True)
d = []
for ln in open(res):
    p = ln.split(); a, b = float(p[2]), float(p[3])
    if a > 0: d.append(100*(b/a-1))
print('N %d mean %+.4f%% se %.4f wins %d/%d invalid %d' % (len(d), st.mean(d), st.stdev(d)/len(d)**.5 if len(d) > 1 else 0, sum(x > 0 for x in d), sum(x != 0 for x in d),
      sum(1 for ln in open(res) if float(ln.split()[3]) == 0)))
