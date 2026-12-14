"""Held-out cases: constrained windows/DAG with budget at the Smith optimum."""
import json,os,random,subprocess
from benchmark import ROOT,generate,write,cost
from local_judge import judge,read_instance
rows=[]
for seed in range(6):
    rng=random.Random(99000+seed);d,_=generate(80,'random',99000+seed)
    a=sorted(range(80),key=lambda u:d['agents'][u][1]/d['agents'][u][2])
    d['edges']=[(a[i],a[j]) for i in range(80) for j in range(i+1,80) if rng.random()<.025]
    for k,u in enumerate(a):d['windows'][u]=(max(0,k-rng.randrange(1,30)),min(79,k+rng.randrange(1,30)))
    d['B']=cost(d,a)
    path=ROOT/'benchmarks'/f'080-budget-stress-{seed}.in';write(d,path);path.with_suffix('.witness').write_text(' '.join(str(u+1) for u in a))
    p=subprocess.run([str(ROOT/'bin/solver')],input=path.read_text(),text=True,capture_output=True,env=dict(os.environ,ROUTE_SECONDS='4.45'),timeout=5)
    result=judge(read_instance(path),p.stdout);rows.append(dict(seed=seed,**result));print(rows[-1],flush=True)
    (ROOT/'results'/f'budget-stress-{seed}.out').write_text(p.stdout)
(ROOT/'results'/'budget-stress.json').write_text(json.dumps(rows,indent=2))
assert all(r['valid'] for r in rows)
