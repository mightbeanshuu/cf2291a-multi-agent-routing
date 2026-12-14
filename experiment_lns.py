"""Paired configuration comparisons, persistent rows, official scorer per run."""
import json,os,subprocess,time
from pathlib import Path
from benchmark import ROOT,generate,write
from official_check import compare
configs={
 'cached-cool':('bin/solver-candidate',{'ROUTE_TEMP':'.5','ROUTE_EPOCH':'.8'}),
 'polish-cool':('bin/solver-dp',{'ROUTE_TEMP':'.5','ROUTE_EPOCH':'.8'}),
 'lns':('bin/solver-lns',{}),
}
folder=ROOT/'results/lns-experiment';folder.mkdir(exist_ok=True)
inputs=ROOT/'benchmarks/holdout';inputs.mkdir(exist_ok=True)
paths=[]
for idx,(n,fam) in enumerate([(120,'random'),(120,'windows'),(120,'dense'),(350,'random'),(350,'planted'),(350,'risk')]):
 d,w=generate(n,fam,63202+idx);path=inputs/f'{n}-{fam}.in';write(d,path);path.with_suffix('.witness').write_text(' '.join(str(u+1) for u in w));paths.append(path)
rows=[]
for seed in (191,773):
 for path in paths:
  for name,(exe,options) in configs.items():
   label=f'{path.stem}-{seed}-{name}';dest=folder/(label+'.out');env=dict(os.environ,ROUTE_SECONDS='1.5',ROUTE_SEED=str(seed),**options)
   t=time.perf_counter();p=subprocess.run([str(ROOT/exe)],input=path.read_text(),text=True,capture_output=True,env=env,timeout=5);elapsed=time.perf_counter()-t
   dest.write_text(p.stdout);dest.with_suffix('.stderr').write_text(p.stderr)
   if p.returncode:raise RuntimeError(p.stderr)
   row=dict(case=path.stem,seed=seed,config=name,wall=elapsed);row.update(json.loads(p.stderr));row.update(compare(path,dest));rows.append(row)
   (folder/'report.json').write_text(json.dumps(rows,indent=2));print(label,round(row['official_score'],5),'trials',row['trials'],flush=True)
print({name:sum(r['official_score'] for r in rows if r['config']==name) for name in configs})
