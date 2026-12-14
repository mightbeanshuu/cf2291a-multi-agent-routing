"""Three-way held-out validation, alternating source order each run."""
import json,subprocess,os,time,hashlib,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT));from official_check import compare
from local_judge import read_instance,judge
names=sys.argv[1:];assert len(names)>=2
folder=ROOT/'results/c912-final-fresh';folder.mkdir(exist_ok=True);assert not (folder/'report.json').exists()
cases=sorted((ROOT/'benchmarks/c912-fresh').glob('*.in'));rows=[]
manifest=dict(configs=[],cases=[str(x.relative_to(ROOT)) for x in cases],seeds=[137,241],seconds=4.75)
for name in names:
 data=(ROOT/(name+'.cpp')).read_bytes();(folder/(name+'.cpp')).write_bytes(data);manifest['configs'].append(dict(name=name,source_sha256=hashlib.sha256(data).hexdigest()))
(folder/'manifest.json').write_text(json.dumps(manifest,indent=2))
for i,path in enumerate(cases):
 for seed in [137,241]:
  for name in (names if (i+seed)%2 else names[::-1]):
   start=time.perf_counter();p=subprocess.run([str(ROOT/'bin'/name)],input=path.read_bytes(),capture_output=True,timeout=12,env=dict(os.environ,ROUTE_SECONDS='4.75',ROUTE_SEED=str(seed)))
   out=folder/f'{path.stem}-{seed}-{name}.out';out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,p.stderr
   row=dict(case=str(path.relative_to(ROOT)),seed=seed,config=name,wall=time.perf_counter()-start,**compare(path,out),telemetry=json.loads(p.stderr),metrics=judge(read_instance(path),p.stdout.decode()));assert row['valid'];rows.append(row)
   (folder/'report.json').write_text(json.dumps(rows,indent=2));print(path.stem,seed,name,round(row['official_score'],6),round(row['telemetry']['seconds'],3),flush=True)
summary={'totals':{name:sum(x['official_score'] for x in rows if x['config']==name) for name in names},'runs':len(rows),'all_valid':all(x['valid'] for x in rows),'max_internal':max(x['telemetry']['seconds'] for x in rows)}
(folder/'summary.json').write_text(json.dumps(summary,indent=2));print(summary)
