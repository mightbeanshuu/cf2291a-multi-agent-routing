"""Offline headroom study. Reference generation is extra time, not free contest work."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys

HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
sys.path.insert(0,str(ROOT))
from official_check import compare
ap=argparse.ArgumentParser()
ap.add_argument('--tag',default='corridor-sparse')
ap.add_argument('--width',default='2000')
ap.add_argument('--discrepancy',default='6')
ap.add_argument('--betas',nargs='+',default=['0','.3'])
ap.add_argument('--binary',default='corridor')
ap.add_argument('--passes',default='2')
ap.add_argument('--noise',default='0')
ap.add_argument('--cases',nargs='+',default=['benchmarks/mirror7/t10','benchmarks/mirror7/t23','claude-v8/sp2/gs10a_.05','claude-v8/sp2/gs23a_.05'])
a=ap.parse_args();D=HERE/a.tag;D.mkdir(exist_ok=True);rows=[]
for case in a.cases:
    name=case.replace('/','_');inp=ROOT/(case+'.in');ref=D/(name+'.ref')
    p=subprocess.run([str(ROOT/'claude-v8/review/champ')],input=inp.read_bytes(),capture_output=True,env=dict(os.environ,ROUTE_SECONDS='1.85',ROUTE_SEED='2291'),timeout=20)
    assert p.returncode==0,p.stderr
    ref.write_bytes(p.stdout);base=compare(inp,ref);assert base['valid']
    for beta in a.betas:
        p=subprocess.run([str(HERE/a.binary),str(inp),str(ref),a.width,a.discrepancy,beta,a.passes,a.noise],capture_output=True,timeout=240)
        out=D/(name+'-'+beta+'.out');out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
        assert p.returncode==0,p.stderr
        row=dict(case=case,beta=beta,width=int(a.width),discrepancy=int(a.discrepancy),passes=int(a.passes),noise=float(a.noise),baseline=base['official_score'],**json.loads(p.stderr),**compare(inp,out));assert row['valid']
        assert row['official_score']+1e-8>=row['baseline']
        rows.append(row);(D/'report.json').write_text(json.dumps(rows,indent=2));print(json.dumps(row),flush=True)
