import argparse
import json
import os
from pathlib import Path
import subprocess
import sys

H = Path(__file__).resolve().parent
ROOT = H.parents[1]
sys.path.insert(0, str(ROOT))
from official_check import compare

ap = argparse.ArgumentParser()
group = ap.add_mutually_exclusive_group()
group.add_argument('--holdout', action='store_true')
group.add_argument('--sparse', action='store_true')
ap.add_argument('--width', default='1000')
ap.add_argument('--modes', nargs='+', type=int, default=[0, 1, 3, 7])
ap.add_argument('--tag')
a = ap.parse_args()
D = H / (a.tag or ('continuation-sparse' if a.sparse else 'continuation-holdout' if a.holdout else 'continuation-pilot'))
D.mkdir(exist_ok=True)
cases = ([f'{f}-{s}' for f in ['f01', 'f02', 'f14'] for s in [913101, 913102, 913103, 913104]]
         if a.holdout else ['f01', 'f02', 'f04', 'f05', 'f12', 'f14', 'f18', 'f25'])
if a.sparse:
    cases = ['benchmarks/mirror7/t10', 'benchmarks/mirror7/t23',
             'claude-v8/sp2/gs10a_.05', 'claude-v8/sp2/gs23a_.05']
rows = []
for ci, case in enumerate(cases):
    inp = H / f'holdout/{case}.in' if a.holdout else ROOT / f'claude-v8/basin/inst/{case}.in'
    ref = H / f'holdout/{case}.out' if a.holdout else ROOT / f'claude-v8/basin/champ/{case}_1.85.out'
    if a.sparse:
        inp = ROOT / (case + '.in')
        ref = H / 'corridor-sparse' / (case.replace('/', '_') + '.ref')
    for mode in a.modes if ci % 2 == 0 else a.modes[::-1]:
        out = D / f'{case.replace("/", "_")}-m{mode}.out'
        env = dict(os.environ, CONT_MODE=str(mode), CONT_WEIGHT='1')
        p = subprocess.run([str(H / 'continuation_probe'), str(inp), str(ref), a.width, '0'],
                           capture_output=True, env=env, timeout=120)
        assert p.returncode == 0, p.stderr
        out.write_bytes(p.stdout)
        out.with_suffix('.stderr').write_bytes(p.stderr)
        row = dict(case=case, continuation_mode=mode, width=int(a.width),
                   implementation='sink-group-v1' if mode & 4 else 'continuation-v1',
                   **json.loads(p.stderr), **compare(inp, out))
        assert row['valid']
        rows.append(row)
        (D / 'report.json').write_text(json.dumps(rows, indent=2))
        print(json.dumps(row), flush=True)
