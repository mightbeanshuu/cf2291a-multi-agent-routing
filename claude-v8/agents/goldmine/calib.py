#!/usr/bin/env python3
"""Calibration harness: run solvers on a mirror suite (max 2 processes in parallel), cache outputs,
compare per-test scores against official protocols and report delta correlation.

usage: calib.py SUITE_DIR [--bins v6,v8f3] [--seeds 1] [--tests 1-25] [--pattern '{t:02d}{s}']
Instance files: SUITE_DIR/tXX.in (and optional variants tXXb.in ...) -- every file whose stem starts
with tXX is treated as an instance of official test XX; the per-test local score is the mean.
"""
import argparse, hashlib, os, re, subprocess, sys, math
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
from official import load
CACHE = Path(os.environ.get('GM_CACHE', '/private/tmp/claude-501/s/616620035818/scratchpad/gmcache'))
CACHE.mkdir(parents=True, exist_ok=True)
BINS = {'v6': HERE/'v6', 'v8f3': HERE/'v8f3', 'v8f25': HERE/'v8f25', 'c13': HERE/'c13'}
OFF = {'v6': 'official-v6', 'v8f3': 'official-v8f-3.0', 'v8f25': 'official-v8f-2.5', 'c13': 'official-diagA-cost1.3'}

def h(p): return hashlib.sha1(Path(p).read_bytes()).hexdigest()[:16]
SECS = None
def run1(bin_name, inst, seed):
    key = f'{bin_name}-{h(BINS[bin_name])}-{h(inst)}-{seed}' + (f'-T{SECS}' if SECS else '')
    out = CACHE/(key+'.out'); sc = CACHE/(key+'.score')
    if sc.exists(): return float(sc.read_text())
    env = dict(os.environ, ROUTE_SEED=str(seed))
    if SECS: env['ROUTE_SECONDS'] = str(SECS)
    with open(inst) as fi, open(out, 'w') as fo:
        subprocess.run([str(BINS[bin_name])], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env, timeout=30)
    r = subprocess.run([str(ROOT/'bin/local_scorer'), str(inst), str(out)], capture_output=True, text=True)
    last = (r.stdout.strip().splitlines() or ['points: 0'])[-1]
    m = re.search(r'points:\s*([\d.eE+-]+)', last); v = float(m.group(1)) if m else 0.0
    sc.write_text(str(v)); return v

def corr(x, y):
    n = len(x); mx = sum(x)/n; my = sum(y)/n
    sxy = sum((a-mx)*(b-my) for a, b in zip(x, y)); sxx = sum((a-mx)**2 for a in x); syy = sum((b-my)**2 for b in y)
    return sxy/math.sqrt(sxx*syy) if sxx > 0 and syy > 0 else float('nan')

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('suite'); ap.add_argument('--bins', default='v6,v8f3')
    ap.add_argument('--seeds', default='1'); ap.add_argument('--tests', default='1-25'); ap.add_argument('-j', type=int, default=2); ap.add_argument('--secs', default=None)
    a = ap.parse_args(); suite = Path(a.suite)
    global SECS; SECS = a.secs
    bins = a.bins.split(','); seeds = [int(s) for s in a.seeds.split(',')]
    lo, hi = map(int, a.tests.split('-')) if '-' in a.tests else (int(a.tests), int(a.tests))
    tests = [t for t in range(lo, hi+1) if list(suite.glob(f't{t:02d}*.in'))]
    jobs = [(b, str(f), s) for t in tests for f in sorted(suite.glob(f't{t:02d}*.in')) for b in bins for s in seeds]
    with ThreadPoolExecutor(a.j) as ex: res = list(ex.map(lambda j: run1(*j), jobs))
    R = {}
    for (b, f, s), v in zip(jobs, res): R.setdefault((b, int(Path(f).stem[1:3])), []).append(v)
    loc = {(b, t): sum(v)/len(v) for (b, t), v in R.items()}
    off = {b: load(OFF[b]) for b in bins}
    print('test ' + ''.join(f'{b+"_loc":>10}{b+"_off":>10}{"ratio":>7}' for b in bins) + (f'{"dLoc%":>8}{"dOff%":>8}' if len(bins) > 1 else ''))
    dl, do = [], []
    for t in tests:
        row = f'{t:4} '
        for b in bins: row += f'{loc[(b,t)]:10.3f}{off[b][t]:10.3f}{loc[(b,t)]/off[b][t]:7.3f}'
        if len(bins) > 1:
            x = 100*(loc[(bins[1], t)]/loc[(bins[0], t)]-1); y = 100*(off[bins[1]][t]/off[bins[0]][t]-1)
            dl.append(x); do.append(y); row += f'{x:8.2f}{y:8.2f}'
        print(row)
    print('tot  ' + ''.join(f'{sum(loc[(b,t)] for t in tests):10.2f}{sum(off[b][t] for t in tests):10.2f}{"":7}' for b in bins))
    if len(bins) > 1 and len(dl) > 2:
        print(f'corr(local delta%, official delta%) over {len(tests)} tests: {corr(dl, do):.3f}')
        lv = [loc[(bins[0], t)] for t in tests]; ov = [off[bins[0]][t] for t in tests]
        print(f'level corr ({bins[0]}): {corr(lv, ov):.3f}; mean |log ratio| {100*sum(abs(math.log(a/b)) for a,b in zip(lv,ov))/len(tests):.2f}%')

if __name__ == '__main__': main()
