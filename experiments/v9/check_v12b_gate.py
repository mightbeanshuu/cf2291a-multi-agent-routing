"""Exercise both sides of the sparse-chain gate, plus hard constraints."""
import hashlib,json,os,subprocess,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from benchmark import generate,write
from official_check import compare
dest=ROOT/'results/v12b-gated-checks';dest.mkdir(exist_ok=True)
rows=[]
for mode in ('clean','below-threshold','at-threshold','decoys-open','decoys-windows','decoys-precedence'):
 d,order=generate(64,'planted',2026121111)
 d['agents']=[(0,o,pi,po) for q,o,pi,po in d['agents']]
 if mode!='clean':
  for u in range(64):
   choices=[v for v in range(64) if v!=u and d['S'][u][v]<50]
   count=1 if mode in ('below-threshold','at-threshold') else 2
   for v in choices[:count]:d['S'][u][v]=70
  if mode=='at-threshold':
   v=next(v for v in range(64) if v!=0 and d['S'][0][v]<50);d['S'][0][v]=70
 if mode in ('decoys-windows','decoys-precedence'):
  for k,u in enumerate(order):d['windows'][u]=(max(0,k-15),min(63,k+15))
 if mode=='decoys-precedence':d['edges']=[(order[k],order[k+5]) for k in range(0,59,3)]
 strong=sum(x>=50 for row in d['S'] for x in row)/64
 if mode=='below-threshold':assert strong==127/64
 if mode=='at-threshold':assert strong==2
 path=dest/(mode+'.in');write(d,path)
 env={k:v for k,v in os.environ.items() if not k.startswith('ROUTE_')}
 env.update(ROUTE_SECONDS='1.2',ROUTE_SEED='99117')
 run=subprocess.run([str(ROOT/'bin/v12b-gated-check')],input=path.read_text(),capture_output=True,text=True,timeout=8,env=env)
 assert run.returncode==0,run.stderr
 out=path.with_suffix('.out');out.write_text(run.stdout);out.with_suffix('.stderr').write_text(run.stderr)
 meta=json.loads(run.stderr);checked=compare(path,out)
 assert checked['valid'] and ((meta['ch_trials']>0)==(strong>=2)),(mode,strong,meta)
 rows.append(dict(case=mode,strong_per_row=strong,**checked,telemetry=meta))
 print(mode,'valid; chain trials',meta['ch_trials'],flush=True)
report=dict(source_sha256=hashlib.sha256((ROOT/'releases/v12b-verified/submission.cpp').read_bytes()).hexdigest(),cases=rows)
(dest/'gate-checks.json').write_text(json.dumps(report,indent=2)+'\n')
