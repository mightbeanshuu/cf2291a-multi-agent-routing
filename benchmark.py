#!/usr/bin/env python3
"""Reproducible planted-feasible instances, process runner, independent scoring."""
import argparse, csv, itertools, json, os, random, subprocess, time
from pathlib import Path
from local_judge import read_instance,judge
from official_check import compare
ROOT=Path(__file__).resolve().parent

def cost(d,a):
    t=d['L'];c=0
    for u in a:
        _,o,pi,po=d['agents'][u];c+=pi*t+po*o;t+=o
    return c

def generate(n,family,seed):
    rng=random.Random(seed);a=list(range(n));rng.shuffle(a)
    agents=[(rng.randrange(100001)/1000,rng.randrange(50001),rng.randrange(1,10001),rng.randrange(1,10001)) for _ in a]
    S=[[0 if i==j else rng.randrange(100001)/1000 for j in range(n)] for i in range(n)]
    R=[[0 if i==j else rng.randrange(1001)/1000 for j in range(n)] for i in range(n)]
    # Matrix index labels above do not affect the distribution; reset diagonals.
    for i in range(n):S[i][i]=R[i][i]=0
    edges=[];windows=[(0,n-1)]*n
    if family in ('windows','dense','chain'):
        prob={'windows':.02,'dense':min(.15,4500/(n*(n-1)/2)),'chain':0}[family]
        edges=[(a[i],a[j]) for i in range(n) for j in range(i+1,n) if rng.random()<prob][:5000]
        if family=='chain':edges=list(zip(a,a[1:]))
        for k,u in enumerate(a):windows[u]=(max(0,k-rng.randrange(1,max(2,n//5))),min(n-1,k+rng.randrange(1,max(2,n//5))))
    if family=='tight':a.sort(key=lambda u:agents[u][1]/agents[u][2])
    if family=='planted':
        for i in range(n):
            for j in range(n):S[i][j]=rng.randrange(10001)/1000 if i!=j else 0
        for u,v in zip(a,a[1:]):S[u][v]=100;R[u][v]=0
    if family=='risk':
        for i in range(n):
            for j in range(n):S[i][j]=100 if i!=j else 0
    d=dict(n=n,L=rng.randrange(1,200001),agents=agents,S=S,R=R,edges=edges,windows=windows)
    d['B']=max(1,int(cost(d,a)*({'tight':1.0001,'planted':3,'risk':3}.get(family,1.15))))
    return d,a

def write(d,path):
    n=d['n'];lines=[f"{n} {d['L']} {d['B']}"]
    lines += [' '.join(map(str,x)) for x in d['agents']]
    lines += [' '.join(f'{x:.3f}' for x in row) for mat in (d['S'],d['R']) for row in mat]
    lines += [str(len(d['edges']))]+[f'{u+1} {v+1}' for u,v in d['edges']]
    lines += [f'{l+1} {r+1}' for l,r in d['windows']]
    path.write_text('\n'.join(lines)+'\n')

def make_suite():
    for k,(n,fam) in enumerate([(8,f) for f in ('random','tight','windows','risk')]+[(n,f) for n in (50,500) for f in ('random','tight','windows','dense','planted','risk','chain')]):
        d,a=generate(n,fam,229100+k);path=ROOT/'benchmarks'/f'{n:03}-{fam}.in';write(d,path)
        path.with_suffix('.witness').write_text(' '.join(str(u+1) for u in a)+'\n')

def run(exe,seconds,seed,tag,pattern):
    dest=ROOT/'results'/tag;dest.mkdir(parents=True,exist_ok=True);rows=[]
    files=sorted((ROOT/'benchmarks').glob(pattern))+[ROOT/'sample-1.in',ROOT/'sample-2.in']
    for path in files:
        d=read_instance(path);env=dict(os.environ,ROUTE_SECONDS=str(seconds),ROUTE_SEED=str(seed),TL=str(seconds),SEED=str(seed));t=time.perf_counter()
        try:
            proc=subprocess.run([str(exe)],input=path.read_text(),text=True,capture_output=True,env=env,timeout=max(5,seconds+.2))
            wall=time.perf_counter()-t;(dest/(path.stem+'.out')).write_text(proc.stdout);(dest/(path.stem+'.stderr')).write_text(proc.stderr)
            result=judge(d,proc.stdout) if proc.returncode==0 else dict(valid=False,score=0,reason='process exit '+str(proc.returncode))
            try:meta=json.loads(proc.stderr) if proc.returncode==0 and proc.stderr.strip() else {}
            except json.JSONDecodeError:meta={}
            if proc.returncode==0:
                checked=compare(path,dest/(path.stem+'.out'));result['official_score']=checked['official_score']
        except subprocess.TimeoutExpired:
            wall=time.perf_counter()-t;result=dict(valid=False,score=0,reason='timeout');meta={}
        row=dict(case=path.name,n=d['n'],seconds=round(wall,4),**result,initial_score=meta.get('initial_score'),trials=meta.get('trials'))
        rows.append(row);print(f"{path.stem:16} valid={result['valid']} score={result['score']:.5f} time={wall:.3f}",flush=True)
    (dest/'report.json').write_text(json.dumps(rows,indent=2))
    keys=sorted(set().union(*(r.keys() for r in rows)))
    with (dest/'report.csv').open('w') as f:w=csv.DictWriter(f,fieldnames=keys);w.writeheader();w.writerows(rows)
    print(json.dumps(dict(valid=sum(r['valid'] for r in rows),total=len(rows),score=sum(r['score'] for r in rows))))

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--generate',action='store_true');p.add_argument('--seconds',type=float,default=4.45);p.add_argument('--seed',type=int,default=2291);p.add_argument('--tag',default='latest');p.add_argument('--exe',default='bin/solver');p.add_argument('--pattern',default='*.in');a=p.parse_args()
    if a.generate:make_suite()
    run((ROOT/a.exe).resolve(),a.seconds,a.seed,a.tag,a.pattern)
