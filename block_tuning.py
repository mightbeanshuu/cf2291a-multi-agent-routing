"""Full-budget block size and stalled-search diversification comparison."""
import argparse,hashlib,json,os,subprocess,time
from benchmark import ROOT
from official_check import compare
p=argparse.ArgumentParser();p.add_argument('--seed',type=int,default=44321);p.add_argument('--tag',default='block-tuning');args=p.parse_args()
dest=ROOT/'results'/args.tag;dest.mkdir(exist_ok=True);assert not (dest/'report.json').exists()
configs=[('block3','solver-blockbeam',{}),('block2','solver-blockbeam',{'ROUTE_BEAM_BLOCK':'2'}),('diverse3','solver-blockdiverse',{}),('diverse2','solver-blockdiverse',{'ROUTE_BEAM_BLOCK':'2'})]
cases=['v5-holdout/180-windows.in','v5-holdout/300-dense.in','v5-holdout/350-windows-mixed-output.in','v5-holdout/400-clusters.in','scattered/500-random.in','diverse/300-zero-output.in']
manifest=dict(seed=args.seed,seconds=4.45,cases=cases,configs=[])
for name,source,extra in configs:
    data=(ROOT/(source+'.cpp')).read_bytes();(dest/(source+'.cpp')).write_bytes(data)
    manifest['configs'].append(dict(name=name,source=source,sha256=hashlib.sha256(data).hexdigest(),binary_sha256=hashlib.sha256((ROOT/'bin'/source).read_bytes()).hexdigest(),env=extra))
(dest/'manifest.json').write_text(json.dumps(manifest,indent=2))
rows=[]
for idx,case in enumerate(cases):
    path=ROOT/'benchmarks'/case
    for name,source,extra in (configs if idx%2==0 else list(reversed(configs))):
        out=dest/(case.replace('/','-').replace('.in','')+'-'+name+'.out')
        env=dict(os.environ,ROUTE_SECONDS='4.45',ROUTE_SEED=str(args.seed),**extra)
        start=time.perf_counter();run=subprocess.run([str(ROOT/'bin'/source)],input=path.read_text(),capture_output=True,text=True,env=env,timeout=6);wall=time.perf_counter()-start
        out.write_text(run.stdout);out.with_suffix('.stderr').write_text(run.stderr);assert run.returncode==0,run.stderr
        row=dict(case=case,config=name,wall=wall,**compare(path,out),telemetry=json.loads(run.stderr));rows.append(row)
        (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,name,row['valid'],round(row['official_score'],6),round(wall,3),flush=True)
summary={name:sum(r['official_score'] for r in rows if r['config']==name) for name,_,_ in configs}
(dest/'summary.json').write_text(json.dumps(summary,indent=2));print(summary,flush=True)
