"""Sequential full-budget runs with source snapshots and both scorers."""
import argparse, hashlib, json, os, subprocess, sys, time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT))
from official_check import compare
from local_judge import read_instance, judge
p=argparse.ArgumentParser()
p.add_argument('--tag',required=True)
p.add_argument('--configs',default='solver-v8-reference,solver-v9-legal,solver-v9-frontier')
p.add_argument('--cases',default='01,03,05,06,10,13,18,23')
p.add_argument('--folder',default='benchmarks/mirror2')
p.add_argument('--seeds',default='71231')
p.add_argument('--timeout',type=float,default=7)
p.add_argument('--resume',action='store_true')
a=p.parse_args();names=a.configs.split(',');seeds=list(map(int,a.seeds.split(',')))
cases=[ROOT/a.folder/('t'+c+'.in') for c in a.cases.split(',')]
dest=ROOT/'results'/a.tag;dest.mkdir(exist_ok=True)
assert a.resume or not (dest/'report.json').exists()
manifest=dict(seconds=4.45,seeds=seeds,cases=[str(x.relative_to(ROOT)) for x in cases],configs=[])
sha=lambda b:hashlib.sha256(b).hexdigest()
for name in names:
 source=(ROOT/(name+'.cpp')).read_bytes()
 if a.resume:assert (dest/(name+'.cpp')).read_bytes()==source,'Source changed since saved run'
 else:(dest/(name+'.cpp')).write_bytes(source)
 manifest['configs'].append(dict(name=name,source_sha256=sha(source),binary_sha256=sha((ROOT/'bin'/name).read_bytes())))
if a.resume:
 assert json.loads((dest/'manifest.json').read_text())==manifest,'Settings or binary changed since saved run'
else:(dest/'manifest.json').write_text(json.dumps(manifest,indent=2))
rows=json.loads((dest/'report.json').read_text()) if a.resume else []
completed={(r['case'],r['seed'],r['config']) for r in rows}
assert len(completed)==len(rows),'Duplicate saved rows'
for i,path in enumerate(cases):
 for seed in seeds:
  order=names[i%len(names):]+names[:i%len(names)]
  for name in order:
   if (str(path.relative_to(ROOT)),seed,name) in completed:continue
   start=time.perf_counter()
   result=subprocess.run([str(ROOT/'bin'/name)],input=path.read_text(),capture_output=True,text=True,timeout=a.timeout,
    env=dict(os.environ,ROUTE_SECONDS='4.45',ROUTE_SEED=str(seed)))
   wall=time.perf_counter()-start
   output=dest/f'{path.stem}-{seed}-{name}.out';output.write_text(result.stdout)
   output.with_suffix('.stderr').write_text(result.stderr)
   assert result.returncode==0,result.stderr
   checked=compare(path,output);assert checked['valid'],checked
   rows.append(dict(case=str(path.relative_to(ROOT)),seed=seed,config=name,wall=wall,
    **checked,telemetry=json.loads(result.stderr),metrics=judge(read_instance(path),result.stdout)))
   pending=dest/'report.json.tmp';pending.write_text(json.dumps(rows,indent=2));pending.replace(dest/'report.json')
   print(path.stem,seed,name,round(checked['official_score'],6),round(wall,3),flush=True)
totals={name:sum(x['official_score'] for x in rows if x['config']==name) for name in names}
pairs={}
for r in rows:pairs.setdefault((r['case'],r['seed']),{})[r['config']]=r['official_score']
summary=dict(totals=totals,comparisons={},valid=len(rows),max_wall=max(x['wall'] for x in rows))
for name in names[1:]:
 deltas=[v[name]-v[names[0]] for v in pairs.values()]
 summary['comparisons'][name]=dict(gain=sum(deltas),wins=sum(d>1e-8 for d in deltas),
  ties=sum(abs(d)<=1e-8 for d in deltas),losses=sum(d< -1e-8 for d in deltas))
(dest/'summary.json').write_text(json.dumps(summary,indent=2)+'\n');print(json.dumps(summary),flush=True)
