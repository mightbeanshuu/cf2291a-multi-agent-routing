#!/usr/bin/env python3
"""Interleaved benchmark harness.
usage: bench.py [-p P] [-r REPS] [-s set1,set2] [-o tag] label=BIN[:ENV=V,ENV2=V] ...
Runs every (config, instance, rep) job through one pool so configs see the same machine load.
Prints per-set sums (mean over reps) of final score, beam score and counts of later-stage gains."""
import sys, os, subprocess, re, json, glob, tempfile, random, collections
from concurrent.futures import ThreadPoolExecutor
ROOT = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
HERE = ROOT + '/claude-v8/agents/review2'
SETS = {'tune': 'benchmarks/tune/*.in', 'mirror7': 'benchmarks/mirror7/t*.in', 'sparse5': 'benchmarks/sparse5/*.in'}
def main():
    a = sys.argv[1:]; P = 4; reps = 1; sets = ['tune']; tag = None; cfgs = []; verbose = False
    while a:
        x = a.pop(0)
        if x == '-p': P = int(a.pop(0))
        elif x == '-r': reps = int(a.pop(0))
        elif x == '-s': sets = a.pop(0).split(',')
        elif x == '-o': tag = a.pop(0)
        elif x == '-v': verbose = True
        else:
            label, rest = x.split('=', 1); parts = rest.split(':', 1); env = {}
            if len(parts) > 1 and parts[1]:
                for kv in parts[1].split(';'):
                    k, v = kv.split('=', 1); env[k] = v
            b = parts[0]
            if not b.startswith('/'): b = ROOT + '/' + b
            cfgs.append((label, b, env))
    inst = []
    for s in sets:
        nm, pats = (s.split(':', 1) + [None])[:2] if ':' in s else (s, None)
        for pat in (pats.split('+') if pats else [SETS.get(s, s)]):
            for f in sorted(glob.glob(ROOT + '/' + pat)): inst.append((nm, f))
    jobs = [(c, i, r) for r in range(reps) for i in inst for c in cfgs]
    tmp = tempfile.mkdtemp(dir='/private/tmp/claude-501/s/616620035818/scratchpad')
    def run(job):
        (label, b, env), (s, f), r = job
        e = dict(os.environ); e.update(env); e['ROUTE_DEBUG'] = '1'
        outp = '%s/%s-%s-%s-%d.out' % (tmp, label, re.sub(r'[^A-Za-z0-9]', '_', s), os.path.basename(os.path.dirname(f)) + '_' + os.path.basename(f), r)
        with open(f) as fi, open(outp, 'w') as fo:
            pr = subprocess.run([b], stdin=fi, stdout=fo, stderr=subprocess.PIPE, env=e)
        err = pr.stderr.decode(errors='replace')
        sc = subprocess.run([ROOT + '/bin/local_scorer', f, outp], stdout=subprocess.PIPE, stderr=subprocess.STDOUT).stdout.decode()
        m = re.search(r'points:\s*([0-9.eE+-]+)', sc); pts = float(m.group(1)) if m else 0.0
        if not m: sys.stderr.write('SCORER FAIL %s %s: %s\n' % (label, f, sc[:200]))
        fb = re.search(r'fb used=\d+ score=([0-9.]+) W=(\d+) sec=([0-9.]+)', err)
        js = {}
        mj = re.search(r'\{"valid".*\}', err)
        if mj:
            try: js = json.loads(mj.group(0))
            except Exception: pass
        rounds = re.findall(r'round (\d+) cap=(\d+) W0=(\d+) avgW=(\d+) sec=([0-9.]+) score=(-?[0-9.]+)', err)
        os.remove(outp)
        return dict(label=label, set=s, inst=os.path.basename(os.path.dirname(f)) + '/' + os.path.basename(f)[:-3], rep=r, pts=pts, fb=float(fb.group(1)) if fb else None,
                    fbsec=float(fb.group(3)) if fb else None, sa=js.get('sa'), beam_gains=js.get('beam_gains'), impr=js.get('improvements'),
                    secs=js.get('seconds'), valid=js.get('valid'), rounds=rounds, rc=pr.returncode,
                    fam=''.join(re.findall(r'(pathFam=\d|corrFam=\d|spIid=\d)', err)), wall=re.findall(r'wall: .*', err))
    with ThreadPoolExecutor(P) as ex: res = list(ex.map(run, jobs))
    if tag:
        with open('%s/results/%s.jsonl' % (HERE, tag), 'a') as fo:
            for r in res: fo.write(json.dumps(r) + '\n')
    agg = collections.defaultdict(list)
    for r in res: agg[(r['set'], r['label'], r['inst'])].append(r)
    labels = [c[0] for c in cfgs]
    if verbose:
        for s, f in inst:
            nm = os.path.basename(os.path.dirname(f)) + '/' + os.path.basename(f)[:-3]; row = '%-8s %-12s' % (s, nm)
            for lb in labels:
                rs = agg[(s, lb, nm)]; row += ' %9.4f' % (sum(x['pts'] for x in rs) / len(rs))
                fbv = [x['fb'] for x in rs if x['fb'] is not None]
                row += ' (fb %8.4f)' % (sum(fbv) / len(fbv)) if fbv else ' (fb   none )'
            print(row)
    print('%-8s %-14s %10s %10s %8s %7s %7s' % ('set', 'label', 'sum_pts', 'sum_fb', 'maxsec', 'bad', 'n'))
    for s in [x.split(':')[0] for x in sets] + ['ALL']:
        for lb in labels:
            tot = 0; totfb = 0; mx = 0; bad = 0; cnt = 0
            for (s2, l2, nm), rs in agg.items():
                if l2 != lb or (s != 'ALL' and s2 != s): continue
                tot += sum(x['pts'] for x in rs) / len(rs); cnt += 1
                fbv = [x['fb'] for x in rs if x['fb'] is not None]; totfb += sum(fbv) / len(fbv) if fbv else sum(x['pts'] for x in rs) / len(rs)
                mx = max([mx] + [x['secs'] or 0 for x in rs]); bad += sum(1 for x in rs if not x['valid'] or x['rc'] != 0 or x['pts'] <= 0)
            print('%-8s %-14s %10.4f %10.4f %8.3f %7d %7d' % (s, lb, tot, totfb, mx, bad, cnt))
main()
