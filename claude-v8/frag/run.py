#!/usr/bin/env python3
# run.py TAG BIN FRAGSPEC TESTS... : paired runs (2 processes): BIN with ROUTE_FRAG=frags/<t>_<spec>.txt vs bin/k1clk, ROUTE_CLOCK=2.55
# FRAGSPEC like 35_1 ; appends "TAG test spec fragScore champScore beamFrag beamChamp broken" to res.txt; deletes outputs
import sys, os, subprocess, concurrent.futures as cf
R = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; D = R + '/claude-v8/frag'; M = R + '/benchmarks/mirror7'
tag, binp, specs, tests = sys.argv[1], sys.argv[2], sys.argv[3].split(','), sys.argv[4:]
def one(cmd, t, fr, o):
    env = dict(os.environ); env['ROUTE_CLOCK'] = os.environ.get('CLK', '2.55'); env['ROUTE_FRAGV'] = '1'
    if fr: env['ROUTE_FRAG'] = fr
    p = subprocess.run(cmd + ' < %s/%s.in > %s' % (M, t, o), shell=True, env=env, stderr=subprocess.PIPE, text=True)
    beam = '-1'; br = '-'
    for l in p.stderr.split('\n'):
        if l.startswith('BEAM '): x = l.split(); beam = x[1]; br = x[3]
    sc = subprocess.run([R + '/bin/local_scorer', M + '/' + t + '.in', o], capture_output=True, text=True).stdout.strip().split('\n')[-1]
    os.remove(o)
    return (sc.split()[-1] if 'points' in sc else '0'), beam, br
for t in tests:
    for sp in specs:
        fr = '%s/frags/%s_%s.txt' % (D, t, sp) if sp != 'none' else ''
        with cf.ThreadPoolExecutor(2) as ex:
            a = ex.submit(one, D + '/' + binp, t, fr, '%s/out/%s_%s_%s_a.out' % (D, tag, t, sp))
            b = ex.submit(one, D + '/bin/k1clk', t, '', '%s/out/%s_%s_%s_b.out' % (D, tag, t, sp))
            ra, rb = a.result(), b.result()
        line = '%s %s %s %s %s %s %s %s' % (tag, t, sp, ra[0], rb[0], ra[1], rb[1], ra[2])
        open(D + '/res.txt', 'a').write(line + '\n'); print(line, flush=True)
