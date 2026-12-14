"""Matched baseline/candidate runs, immutable source snapshots and official checks."""
import argparse,hashlib,json,os,subprocess,time
from benchmark import ROOT
from official_check import compare
from local_judge import read_instance,judge
p=argparse.ArgumentParser()
p.add_argument('--candidate',required=True)
p.add_argument('--baseline',default='solver-v4')
p.add_argument('--tag',required=True)
p.add_argument('--seconds',type=float,default=4.45)
p.add_argument('--timeout',type=float,default=None)
p.add_argument('--seeds',default='137,241')
p.add_argument('--cases',action='append',required=True)
p.add_argument('--env',action='append',default=[])
p.add_argument('--baseline-env',action='append',default=[])
a=p.parse_args();extra=dict(x.split('=',1) for x in a.env);baseline_extra=dict(x.split('=',1) for x in a.baseline_env)
files=sorted(set(path for pattern in a.cases for path in ROOT.glob(pattern)))
assert files,'No inputs selected'
dest=ROOT/'results'/a.tag;dest.mkdir(exist_ok=True)
assert not (dest/'report.json').exists(),'Choose a new tag to preserve completed runs'
baseline_name='v4' if a.baseline=='solver-v4' else a.baseline
configs=[(baseline_name,a.baseline+'.cpp','bin/'+a.baseline,baseline_extra),(a.candidate,a.candidate+'.cpp','bin/'+a.candidate,extra)]
manifest=dict(seconds=a.seconds,seeds=a.seeds,cases=[str(x.relative_to(ROOT)) for x in files],configs=[])
for name,src,exe,env in configs:
    source=(ROOT/src).read_bytes();(dest/src).write_bytes(source)
    manifest['configs'].append(dict(name=name,source=src,source_sha256=hashlib.sha256(source).hexdigest(),binary_sha256=hashlib.sha256((ROOT/exe).read_bytes()).hexdigest(),env=env))
(dest/'manifest.json').write_text(json.dumps(manifest,indent=2))
rows=[]
for i,path in enumerate(files):
    for seed in map(int,a.seeds.split(',')):
        for name,src,exe,extra in (configs if (i+seed)%2 else list(reversed(configs))):
            stem='-'.join(path.relative_to(ROOT).with_suffix('').parts[1:]);out=dest/f'{stem}-{seed}-{name}.out'
            env=dict(os.environ,ROUTE_SECONDS=str(a.seconds),ROUTE_SEED=str(seed),**extra)
            t=time.perf_counter();run=subprocess.run([str(ROOT/exe)],input=path.read_text(),capture_output=True,text=True,env=env,timeout=a.timeout or max(7,a.seconds*1.5+1));wall=time.perf_counter()-t
            out.write_text(run.stdout);out.with_suffix('.stderr').write_text(run.stderr)
            assert run.returncode==0,run.stderr
            row=dict(case=str(path.relative_to(ROOT)),seed=seed,config=name,wall=wall,**compare(path,out),telemetry=json.loads(run.stderr),metrics=judge(read_instance(path),run.stdout))
            rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2))
            print(stem,seed,name,row['valid'],round(row['official_score'],6),round(wall,3),flush=True)
totals={name:sum(r['official_score'] for r in rows if r['config']==name) for name,_,_,_ in configs}
paired={}
for r in rows:paired.setdefault((r['case'],r['seed']),{})[r['config']]=r['official_score']
deltas=[v[a.candidate]-v[baseline_name] for v in paired.values()]
summary=dict(totals=totals,gain=sum(deltas),wins=sum(x>1e-8 for x in deltas),ties=sum(abs(x)<=1e-8 for x in deltas),losses=sum(x< -1e-8 for x in deltas),valid=sum(r['valid'] for r in rows),runs=len(rows),max_wall=max(r['wall'] for r in rows))
(dest/'summary.json').write_text(json.dumps(summary,indent=2));print(json.dumps(summary),flush=True)
