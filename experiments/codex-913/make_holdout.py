"""Fresh IID link matrices on frozen, feasible dense constraint skeletons.

This intentionally does not claim independent costs/windows: those are reused.
No hidden-test data is read or encoded.
"""
import json
import os
from pathlib import Path
import random
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT))
from official_check import compare

D = HERE / 'holdout'
D.mkdir(exist_ok=True)
manifest = []
for family in ['f01', 'f02', 'f14']:
    src = ROOT / f'claude-v8/basin/inst/{family}.in'
    tokens = src.read_text().split()
    n = int(tokens[0])
    offset = 3 + 4*n
    for seed in [913101, 913102, 913103, 913104]:
        rng = random.Random(seed + int(family[1:])*10000)
        ss = ['0' if i == j else str(rng.randrange(100001)/1000) for i in range(n) for j in range(n)]
        rr = ['0' if i == j else str(rng.randrange(1001)/1000) for i in range(n) for j in range(n)]
        name = f'{family}-{seed}'
        inp, out = D / f'{name}.in', D / f'{name}.out'
        inp.write_text(' '.join(tokens[:offset] + ss + rr + tokens[offset+2*n*n:]) + '\n')
        env = dict(os.environ, ROUTE_SECONDS='1.85', ROUTE_SEED='2291')
        proc = subprocess.run([str(ROOT/'claude-v8/review/champ')], input=inp.read_bytes(), capture_output=True, env=env, timeout=20)
        assert proc.returncode == 0, proc.stderr
        out.write_bytes(proc.stdout)
        out.with_suffix('.stderr').write_bytes(proc.stderr)
        result = compare(inp, out)
        assert result['valid'], result
        row = dict(name=name, template=str(src.relative_to(ROOT)), seed=seed, **result)
        manifest.append(row)
        (D/'manifest.json').write_text(json.dumps(manifest, indent=2))
        print(json.dumps(row), flush=True)
