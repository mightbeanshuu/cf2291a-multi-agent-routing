#!/usr/bin/env python3
"""Scan generator knobs (eps, hw) for a test and print EDF C/B and EDF points vs official probe1."""
import sys, itertools
from pathlib import Path
import gen_mirror2 as G, stats as ST
tmp = Path('/private/tmp/claude-501/s/616620035818/scratchpad/edf.in')
tests = G.parse_tests(sys.argv[1]); epss = [float(x) for x in sys.argv[2].split(',')]; hws = [float(x) for x in sys.argv[3].split(',')]; sps = [float(x) for x in (sys.argv[4] if len(sys.argv) > 4 else '0').split(',')]
seeds = [1, 2]
for t in tests:
    for e, h, sp in itertools.product(epss, hws, sps):
        res = []
        for s in seeds:
            txt, _ = G.make(t, 2291_000+100*t+s, dict(eps=e, hw=h, espan=sp)); tmp.write_text(txt)
            d = ST.read(tmp); sc, c = ST.score(d, ST.edf(d)); res.append((sc, c/d['B'], d['B']/ST.cost(d, ST.smith(d))))
        print(f'#{t:2} off={G.EDF_OFF[t]:6.2f} eps={e:.3f} hw={h:.3f} sp={sp:.3f} ' + ' '.join(f'[{sc:6.2f} C/B={cb:.3f} sl={sl:.3f}]' for sc, cb, sl in res), flush=True)
