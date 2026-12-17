import argparse
import json
import os
from pathlib import Path
import subprocess
import sys

H=Path(__file__).resolve().parent;ROOT=H.parents[1]
sys.path.insert(0,str(ROOT))
from official_check import compare
ap=argparse.ArgumentParser()
ap.add_argument('--tag',required=True)
ap.add_argument('--binary',default='fast_cont_probe')
ap.add_argument('--holdout',action='store_true')
ap.add_argument('--width',type=int,default=3000)
ap.add_argument('--seconds',type=float,default=0)
ap.add_argument('--pools',type=int,nargs='+',default=[-1,1,2,4])
ap.add_argument('--reps',type=int,default=1)
a=ap.parse_args();D=H/a.tag;D.mkdir(exist_ok=True)
cases=['benchmarks/mirror7/t10','benchmarks/mirror7/t23','claude-v8/sp2/gs10a_.05','claude-v8/sp2/gs23a_.05']
if a.holdout:
    cases=['benchmarks/ms7e/'+c for c in ['t10_e1','t10_e2','t23_e1','t23_e2']]
    cases+=['benchmarks/lp16/'+c for c in ['s10a','s10b','s23a','s23b']]
rows=[]
for ci,case in enumerate(cases):
    name=case.replace('/','_');inp=ROOT/(case+'.in')
    ref=H/'corridor-sparse'/(name+'.ref')
    if not ref.exists():
        ref=D/(name+'.ref')
        if not ref.exists():
            p=subprocess.run([str(ROOT/'claude-v8/review/champ')],input=inp.read_bytes(),capture_output=True,
                             env=dict(os.environ,ROUTE_SECONDS='1.85',ROUTE_SEED='2291'),timeout=30)
            assert p.returncode==0,p.stderr;ref.write_bytes(p.stdout);assert compare(inp,ref)['valid']
    for rep in range(a.reps):
        for pool in a.pools if (ci+rep)%2==0 else a.pools[::-1]:
            env=dict(os.environ,FAST_CONT=str(int(pool>=0)),FAST_CONT_POOL=str(max(0,pool)))
            p=subprocess.run([str(H/a.binary),str(inp),str(ref),str(a.width),'0','8',str(a.seconds)],
                             capture_output=True,env=env,timeout=120)
            assert p.returncode==0,(case,pool,p.stderr)
            out=D/f'{name}-p{pool}-r{rep}.out';out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
            row=dict(case=case,pool=pool,rep=rep,width=a.width,seconds=a.seconds,**json.loads(p.stderr),**compare(inp,out))
            assert row['valid'];rows.append(row)
            (D/'report.json').write_text(json.dumps(rows,indent=2));print(json.dumps(row),flush=True)
