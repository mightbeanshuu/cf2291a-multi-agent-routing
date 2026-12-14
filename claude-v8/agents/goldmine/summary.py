#!/usr/bin/env python3
"""Summary of a calibrated suite over several solver versions (uses calib.py cache; runs what is missing,
max 2 parallel).  usage: summary.py SUITE [--seeds 1] [--bins v6,c13,v8f25,v8f3]
Prints per-test local vs official levels, deltas vs v6, delta correlations and totals."""
import argparse, math, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
HERE = Path(__file__).resolve().parent; sys.path.insert(0, str(HERE))
import calib as CA
from official import load

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('suite'); ap.add_argument('--seeds', default='1')
    ap.add_argument('--bins', default='v6,c13,v8f25,v8f3'); a = ap.parse_args()
    suite = Path(a.suite); bins = a.bins.split(','); seeds = [int(s) for s in a.seeds.split(',')]
    files = sorted(suite.glob('t*.in'))
    jobs = [(b, str(f), s) for f in files for b in bins for s in seeds]
    with ThreadPoolExecutor(2) as ex: res = list(ex.map(lambda j: CA.run1(*j), jobs))
    R = {}
    for (b, f, s), v in zip(jobs, res): R.setdefault((b, int(Path(f).stem[1:3])), []).append(v)
    tests = sorted({t for _, t in R})
    loc = {k: sum(v)/len(v) for k, v in R.items()}; off = {b: load(CA.OFF[b]) for b in bins}
    base = bins[0]
    hdr = f'{"test":>4} {"off_"+base:>9} {"loc_"+base:>9} {"ratio":>6} ' + ' '.join(f'{"d_"+b+" off/loc %":>18}' for b in bins[1:])
    print(hdr)
    for t in tests:
        row = f'{t:4} {off[base][t]:9.3f} {loc[(base,t)]:9.3f} {loc[(base,t)]/off[base][t]:6.3f} '
        for b in bins[1:]:
            row += f'   {100*(off[b][t]/off[base][t]-1):+7.2f}/{100*(loc[(b,t)]/loc[(base,t)]-1):+7.2f}'
        print(row)
    print('totals (local / official):')
    for b in bins: print(f'  {b:6} {sum(loc[(b,t)] for t in tests):9.3f} / {sum(off[b][t] for t in tests):9.3f}')
    for b in bins[1:]:
        x = [100*(loc[(b,t)]/loc[(base,t)]-1) for t in tests]; y = [100*(off[b][t]/off[base][t]-1) for t in tests]
        print(f'corr(delta {b}-{base}) local vs official over {len(tests)} tests: {CA.corr(x, y):.3f}')
    lv = [loc[(base,t)] for t in tests]; ov = [off[base][t] for t in tests]
    print(f'level: corr {CA.corr(lv, ov):.3f}, mean |log ratio| {100*sum(abs(math.log(p/q)) for p, q in zip(lv, ov))/len(tests):.2f}%, '
          f'max {100*max(abs(math.log(p/q)) for p, q in zip(lv, ov)):.1f}%')

if __name__ == '__main__': main()
