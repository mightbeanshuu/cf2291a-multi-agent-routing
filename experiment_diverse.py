"""Previously unused distributions; paired full-budget comparison."""
import hashlib,json,os,random,subprocess,time
from benchmark import ROOT,generate,write,cost
from official_check import compare
folder=ROOT/'results/diverse-full';folder.mkdir(exist_ok=True)
cases=ROOT/'benchmarks/diverse';cases.mkdir(exist_ok=True)
specs=[(120,'low-gain'),(120,'risk-conflict'),(160,'clustered'),(160,'constrained-path'),(300,'equal-cost'),(300,'zero-output'),(500,'narrow-gain'),(500,'tight-path')]
for ix,(n,family) in enumerate(specs):
    rng=random.Random(182000+ix);d,w=generate(n,'windows' if family in ('constrained-path','tight-path') else 'random',182000+ix)
    if family=='low-gain':
        for i in range(n):
            for j in range(n):d['S'][i][j]=round(d['S'][i][j]/100,3)
    if family=='narrow-gain':
        for i in range(n):
            for j in range(n):d['S'][i][j]=round(99+d['S'][i][j]/100,3) if i!=j else 0
    if family=='risk-conflict':
        for i in range(n):
            for j in range(n):d['R'][i][j]=round(d['S'][i][j]/100,3)
    if family=='clustered':
        label=list(range(n));rng.shuffle(label)
        for i in range(n):
            for j in range(n):d['S'][i][j]=round((70+d['S'][i][j]*.3) if label[i]//20==label[j]//20 else d['S'][i][j]*.15,3) if i!=j else 0
    if family in ('constrained-path','tight-path'):
        for i in range(n):
            for j in range(n):d['S'][i][j]=round(d['S'][i][j]*.2,3)
        for u,v in zip(w,w[1:]):d['S'][u][v]=100;d['R'][u][v]=0
    if family=='equal-cost':d['agents']=[(q,100,10,po) for q,o,pi,po in d['agents']]
    if family=='zero-output':d['agents']=[(q,0 if i%3 else o,pi,po) for i,(q,o,pi,po) in enumerate(d['agents'])]
    d['B']=max(1,int(cost(d,w)*(1.01 if family=='tight-path' else 1.2)))
    path=cases/f'{n}-{family}.in';write(d,path);path.with_suffix('.witness').write_text(' '.join(str(u+1) for u in w)+'\n')
configs=[('v4','solver-v4.cpp','bin/solver-v4'),('submitted3','user-submitted-3.cpp','bin/user-submitted-3')]
manifest=dict(seconds=4.45,seed=1109,sources={})
for name,source,exe in configs:
    data=(ROOT/source).read_bytes();(folder/source).write_bytes(data);manifest['sources'][name]=hashlib.sha256(data).hexdigest()
(folder/'manifest.json').write_text(json.dumps(manifest,indent=2))
rows=[]
for ix,path in enumerate(sorted(cases.glob('*.in'))):
    for name,source,exe in configs if ix%2==0 else list(reversed(configs)):
        out=folder/f'{path.stem}-{name}.out';env=dict(os.environ,TL='4.45',SEED='1109',ROUTE_SECONDS='4.45',ROUTE_SEED='1109')
        t=time.perf_counter();proc=subprocess.run([str(ROOT/exe)],input=path.read_text(),text=True,capture_output=True,env=env,timeout=6);wall=time.perf_counter()-t
        out.write_text(proc.stdout);out.with_suffix('.stderr').write_text(proc.stderr);assert proc.returncode==0,proc.stderr
        row=dict(case=path.stem,config=name,wall=wall,**compare(path,out))
        if row['valid']:
            bound=subprocess.run([str(ROOT/'bin/score_bound'),str(path),str(out)],text=True,capture_output=True,check=True)
            row['bound']=json.loads(bound.stdout)
        rows.append(row);(folder/'report.json').write_text(json.dumps(rows,indent=2))
        print(path.stem,name,row['valid'],round(row['official_score'],6),round(wall,3),flush=True)
print({name:sum(r['official_score'] for r in rows if r['config']==name) for name,_,_ in configs},flush=True)
