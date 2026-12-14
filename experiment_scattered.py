"""Paired runs; preserve sources, seeds, outputs, timings and both judge results."""
import argparse, hashlib, json, os, subprocess, time
from benchmark import ROOT, generate, write
from official_check import compare

p=argparse.ArgumentParser()
p.add_argument('--seconds',type=float,default=2)
p.add_argument('--seeds',default='619,1013')
p.add_argument('--tag',default='scattered-pilot')
p.add_argument('--submitted',action='store_true')
p.add_argument('--blocks',action='store_true',help='Compare block descent to v4 instead of scattered DP')
a=p.parse_args()
cases=ROOT/'benchmarks/scattered';cases.mkdir(exist_ok=True)
for idx,(n,family) in enumerate([(100,'random'),(100,'windows'),(100,'dense'),(500,'random'),(500,'windows'),(500,'risk')]):
    path=cases/f'{n}-{family}.in'
    if not path.exists():
        d,w=generate(n,family,920000+idx);write(d,path)
        path.with_suffix('.witness').write_text(' '.join(str(u+1) for u in w)+'\n')
dest=ROOT/'results'/a.tag;dest.mkdir(exist_ok=True)
configs=[('v4','solver-v4.cpp','bin/solver-v4'),('scattered','solver-scattered.cpp','bin/solver-scattered')]
if a.blocks:configs[1]=('blocks','solver-blocks.cpp','bin/solver-blocks')
if a.submitted:configs.append(('submitted3','user-submitted-3.cpp','bin/user-submitted-3'))
manifest=dict(seconds=a.seconds,seeds=a.seeds,configs=[])
for name,source,exe in configs:
    data=(ROOT/source).read_bytes();(dest/source).write_bytes(data)
    manifest['configs'].append(dict(name=name,source=source,exe=exe,sha256=hashlib.sha256(data).hexdigest()))
(dest/'manifest.json').write_text(json.dumps(manifest,indent=2))
rows=[]
for path in sorted(cases.glob('*.in')):
    for seed in map(int,a.seeds.split(',')):
        # Alternate order to reduce consistent thermal/order bias.
        ordered=configs if seed%2 else list(reversed(configs))
        for name,source,exe in ordered:
            env=dict(os.environ,TL=str(a.seconds),SEED=str(seed),ROUTE_SECONDS=str(a.seconds),ROUTE_SEED=str(seed))
            out=dest/f'{path.stem}-{seed}-{name}.out';t=time.perf_counter()
            proc=subprocess.run([str(ROOT/exe)],input=path.read_text(),text=True,capture_output=True,env=env,timeout=max(6,a.seconds+1))
            wall=time.perf_counter()-t;out.write_text(proc.stdout);out.with_suffix('.stderr').write_text(proc.stderr)
            assert proc.returncode==0,proc.stderr
            row=dict(case=path.stem,seed=seed,config=name,wall=wall,**compare(path,out))
            rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2))
            print(path.stem,seed,name,round(row['official_score'],6),round(wall,3),flush=True)
print({name:sum(r['official_score'] for r in rows if r['config']==name) for name,_,_ in configs},flush=True)
