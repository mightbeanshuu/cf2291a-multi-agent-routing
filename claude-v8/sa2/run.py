# run.py TAG "CMD" SEEDS FILES... : runs CMD < file (env ROUTE_SEED, ROUTE_SECONDS/LS_SEC from env) with 2 workers
# appends "TAG SEED set inst score cpu" to lsx/res.txt ; deletes outputs after scoring
import sys, os, subprocess, concurrent.futures as cf, time, resource
R = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
D = R + '/claude-v8/sa2'
jobs = []
# usage: run.py SPEC... where SPEC = TAG=CMD ; then -s seeds -f files ; -j workers
args = sys.argv[1:]
specs = []; seeds = []; files = []; mode = None; J = 2
for a in args:
    if a in ('-s', '-f', '-j'): mode = a; continue
    if mode is None: t, c = a.split('=', 1); specs.append((t, c))
    elif mode == '-s': seeds.append(int(a))
    elif mode == '-j': J = int(a)
    else: files.append(a)
for f in files:
    for s in seeds:
        for t, c in specs:
            jobs.append((t, c, s, f))
def run(j):
    t, c, s, f = j
    st = os.path.basename(os.path.dirname(f)); nm = os.path.basename(f)[:-3]
    o = '%s/out/%s_%d_%s_%s.out' % (D, t, s, st, nm)
    env = dict(os.environ); env['ROUTE_SEED'] = str(s)
    t0 = time.time()
    p = subprocess.run('/usr/bin/time -p ' + c + ' < ' + f + ' > ' + o, shell=True, env=env, stderr=subprocess.PIPE, text=True)
    cpu = '?'
    for l in p.stderr.split('\n'):
        if l.startswith('user'): cpu = l.split()[1]
    sc = subprocess.run([R + '/bin/local_scorer', f, o], capture_output=True, text=True).stdout.strip().split('\n')[-1]
    v = sc.split()[-1] if 'points' in sc else '0'
    os.remove(o)
    line = '%s %d %s %s %s %s' % (t, s, st, nm, v, cpu)
    with open(D + '/res.txt', 'a') as fh: fh.write(line + '\n')
    return line
with cf.ThreadPoolExecutor(J) as ex:
    for r in ex.map(run, jobs): print(r, flush=True)
