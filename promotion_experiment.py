"""Full-budget candidate selection on previously unused instance seeds."""
import json,os,subprocess,time
from benchmark import ROOT,generate,write
from official_check import compare
folder=ROOT/'results/promotion';folder.mkdir(exist_ok=True);inputs=ROOT/'benchmarks/promotion';inputs.mkdir(exist_ok=True)
configs={'v3':'bin/solver-v3','window-dp':'bin/solver-lns','constructor':'bin/solver-construct'}
rows=[]
for idx,(n,fam) in enumerate([(100,'random'),(100,'dense'),(100,'windows'),(500,'random'),(500,'dense'),(500,'windows'),(500,'planted'),(500,'risk')]):
 d,w=generate(n,fam,782100+idx);path=inputs/f'{n}-{fam}.in';write(d,path);path.with_suffix('.witness').write_text(' '.join(str(u+1) for u in w))
 for name,exe in configs.items():
  label=f'{path.stem}-{name}';out=folder/(label+'.out');env=dict(os.environ,ROUTE_SECONDS='4.45',ROUTE_SEED='471')
  t=time.perf_counter();p=subprocess.run([str(ROOT/exe)],input=path.read_text(),text=True,capture_output=True,env=env,timeout=5);wall=time.perf_counter()-t
  out.write_text(p.stdout);out.with_suffix('.stderr').write_text(p.stderr)
  if p.returncode:raise RuntimeError(p.stderr)
  row=dict(case=path.stem,config=name,wall=wall);row.update(json.loads(p.stderr));row.update(compare(path,out));rows.append(row)
  (folder/'report.json').write_text(json.dumps(rows,indent=2));print(label,round(row['official_score'],6),round(wall,3),flush=True)
print({name:sum(r['official_score'] for r in rows if r['config']==name) for name in configs})
