"""Check relaxation against every feasible permutation of tiny instances."""
import itertools,json,subprocess,tempfile
from benchmark import ROOT,generate,write,cost
from local_judge import judge
checks=0
with tempfile.TemporaryDirectory(dir=ROOT/'results') as td:
    from pathlib import Path
    path=Path(td)/'case.in';out=Path(td)/'case.out'
    for seed in range(12):
        d,w=generate(7,['random','windows','dense','tight','risk','chain'][seed%6],39000+seed)
        write(d,path);out.write_text(' '.join(str(u+1) for u in w))
        run=subprocess.run([str(ROOT/'bin/score_bound'),str(path),str(out)],text=True,capture_output=True,check=True)
        bound=json.loads(run.stdout);opt=0;minimum=10**30
        for p in itertools.permutations(range(7)):
            ps=[0]*7
            for k,u in enumerate(p):ps[u]=k
            if any(not l<=ps[u]<=r for u,(l,r) in enumerate(d['windows'])) or any(ps[u]>=ps[v] for u,v in d['edges']):continue
            minimum=min(minimum,cost(d,p))
            opt=max(opt,judge(d,' '.join(str(u+1) for u in p))['score'])
        assert bound['upper_bound']+1e-8>=opt,(seed,bound,opt)
        assert bound['cost_lower_bound']<=minimum,(seed,bound,minimum)
        assert abs(bound['score']-judge(d,out.read_text())['score'])<1e-8
        checks+=3
    for q in (0,30):
        d=dict(n=1,L=1,B=2,agents=[(q,0,1,1)],S=[[0]],R=[[0]],edges=[],windows=[(0,0)])
        write(d,path);out.write_text('1')
        r=json.loads(subprocess.check_output([str(ROOT/'bin/score_bound'),str(path),str(out)],text=True))
        assert abs(r['upper_bound']-r['score'])<1e-8;checks+=1
report=dict(passed=checks,exhaustive_instances=12,n=7,special_n1_cases=2)
(ROOT/'results/bound-verification.json').write_text(json.dumps(report,indent=2))
print(report)
