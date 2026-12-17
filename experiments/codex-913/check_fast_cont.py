import argparse
import json
import os
from pathlib import Path
import subprocess
import sys

H=Path(__file__).resolve().parent
sys.path.insert(0,str(H.parents[1]))
from official_check import compare
ap=argparse.ArgumentParser();ap.add_argument('--binary',default='fast_cont_audit');ap.add_argument('--tag',default='fast-cont-check');a=ap.parse_args()
D=H/a.tag;D.mkdir(exist_ok=True)
rows=[]
for seed in range(12):
    inp=H/f'corridor-check/{seed}.in';ref=H/f'corridor-check/{seed}.ref'
    for pool in [0,1,2,4]:
        p=subprocess.run([str(H/a.binary),str(inp),str(ref),'64','0'],
                         env=dict(os.environ,FAST_CONT='1',FAST_CONT_POOL=str(pool)),capture_output=True,timeout=30)
        assert p.returncode==0,p.stderr
        if pool==0:
            assert p.stdout==(H/f'continuation-check/{seed}-m7.out').read_bytes(),(seed,'full correction changed output')
        out=D/f'{seed}-p{pool}.out';out.write_bytes(p.stdout)
        row=dict(seed=seed,pool=pool,**compare(inp,out));assert row['valid'];rows.append(row)
(D/'report.json').write_text(json.dumps(rows,indent=2))
print(json.dumps(dict(runs=len(rows),all_valid=True,exact_controls_identical=True,cache_audit=True)))
