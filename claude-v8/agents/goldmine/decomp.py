#!/usr/bin/env python3
"""Decompose cached solver outputs: points = 100*(Q+G)/U * exp(-C/B) * exp(-.002E).
usage: decomp.py SUITE BIN [SEED]"""
import sys, math
from pathlib import Path
import numpy as np
import stats as ST, calib as CA
suite = Path(sys.argv[1]); b = sys.argv[2]; seed = sys.argv[3] if len(sys.argv) > 3 else '1'; secs = sys.argv[4] if len(sys.argv) > 4 else None
print('inst   QG/U   C/B  1/slack  E/(n-1)  Sbar   pts   fS50  edfC/B  qbar')
for f in sorted(suite.glob('t*.in')):
    key = f'{b}-{CA.h(CA.BINS[b])}-{CA.h(f)}-{seed}' + (f'-T{secs}' if secs else ''); out = CA.CACHE/(key+'.out')
    if not out.exists(): continue
    d = ST.read(f); p = np.array(out.read_text().split(), int)-1; n = d['n']
    Q = d['q'].sum(); U = Q+100*(n-1); s = d['S'][p[:-1], p[1:]]; r = d['R'][p[:-1], p[1:]]
    c = ST.cost(d, p); cs = ST.cost(d, ST.smith(d)); sc, _ = ST.score(d, p); _, ce = ST.score(d, ST.edf(d))
    print(f'{f.stem:5} {(Q+s.sum())/U:.3f} {c/d["B"]:.3f} {cs/d["B"]:.3f}   {r.mean():.3f}   {s.mean():5.1f} {sc:6.2f} {np.mean(s>=50):.2f}  {ce/d["B"]:.3f}  {d["q"].mean():.1f}')
