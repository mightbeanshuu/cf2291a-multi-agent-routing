from pathlib import Path
import os,subprocess,sys,json,random
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from benchmark import generate,write,cost
from official_check import compare
from local_judge import judge
dest=ROOT/'results/c923-degree-check';dest.mkdir(exist_ok=True);rows=[]
for seed in range(24):
    n=7 if seed<12 else 35
    family=['random','windows','dense','tight','risk','chain'][seed%6]
    d,witness=generate(n,family,923000+seed);rng=random.Random(seed)
    d['B']=max(d['B'],int(cost(d,witness)*2))
    path=dest/f'{seed}.in';write(d,path);orders=[witness]
    for i in range(100):
        p=orders[-1].copy();a,b=rng.sample(range(n),2);p[a],p[b]=p[b],p[a]
        if judge(d,' '.join(str(x+1) for x in p))['valid']:orders.append(p)
    parents=[]
    for i,p in enumerate(orders[-6:]):
        out=dest/f'{seed}-parent{i}.out';out.write_text(' '.join(str(x+1) for x in p)+'\n');parents.append(str(out))
    listing=dest/f'{seed}.parents';listing.write_text('\n'.join(parents)+'\n')
    out=dest/f'{seed}.out'
    proc=subprocess.run([str(ROOT/'experiments/codex-923/scc-check')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_PARENTS=str(listing),DB_WIDTH='1000'),timeout=60)
    out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
    assert proc.returncode==0,(seed,proc.returncode,proc.stderr)
    row=dict(seed=seed,n=n,family=family,**compare(path,out));assert row['valid'],row
    allowed={(p[i],p[i+1]) for p in orders[-6:] for i in range(n-1)}
    answer=[int(x)-1 for x in proc.stdout.split()];assert all((a,b) in allowed for a,b in zip(answer,answer[1:]))
    rows.append(row)
    (dest/'report.json').write_text(json.dumps(rows,indent=2))
print(len(rows),'valid union routes; incremental degrees audited under ASan/UBSan')
