#!/usr/bin/env python3
"""Compare static stats + probe1 EDF score of a mirror suite with the decoded official values."""
import sys
from pathlib import Path
import gen_mirror2 as G, stats as ST
for f in sorted(Path(sys.argv[1]).glob('t*.in')):
    t = int(f.stem[1:3]); s = ST.inst_stats(ST.read(f)); n, mn, wf, sl, fam = G.DEC[t]
    print(f'{f.stem:4} {fam:3} n={s["n"]:3} win={s["win"]:.2f} slack={s["slack"]:.3f}/{sl:.2f} S={s["meanS"]:4.1f} R={s["meanR"]:.2f} '
          f'Rhi={s["Rhi"]:.2f} Rlo={s["Rlo"]:.2f} q={s["q"]:4.1f} f75={s["f75"]:.2f} f25={s["f25"]:.2f} rmax={s["rowmax"]:4.1f} '
          f'EDF={s["edf"]:6.2f}/{G.EDF_OFF[t]:6.2f} C/B={s["edfCB"]:.3f}')
