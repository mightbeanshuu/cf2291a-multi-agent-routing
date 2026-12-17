import json
import os
from pathlib import Path
import subprocess
import sys

H = Path(__file__).resolve().parent
sys.path.insert(0, str(H.parents[1]))
from official_check import compare

D = H / 'continuation-check'
D.mkdir(exist_ok=True)
rows = []
for seed in range(12):
    inp = H / f'corridor-check/{seed}.in'
    ref = H / f'corridor-check/{seed}.ref'
    for mode in [1, 3, 4, 7]:
        p = subprocess.run([str(H / 'continuation_audit'), str(inp), str(ref), '64', '0'],
                           capture_output=True, timeout=30,
                           env=dict(os.environ, CONT_MODE=str(mode), CONT_WEIGHT='1'))
        assert p.returncode == 0, p.stderr
        out = D / f'{seed}-m{mode}.out'
        out.write_bytes(p.stdout)
        out.with_suffix('.stderr').write_bytes(p.stderr)
        row = dict(seed=seed, continuation_mode=mode, **compare(inp, out))
        assert row['valid']
        rows.append(row)
(D / 'report.json').write_text(json.dumps(rows, indent=2))
print(json.dumps(dict(runs=len(rows), all_valid=True, correction_audit=True)))
