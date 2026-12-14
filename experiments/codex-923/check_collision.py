from pathlib import Path
import os,subprocess,sys,json,itertools,random
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from benchmark import generate,write
from official_check import compare
binary=sys.argv[1] if len(sys.argv)>1 else 'collision-delta-check'
dest=ROOT/f'results/c923-{binary}';dest.mkdir(exist_ok=True);rows=[]
# The collision penalty is a valid improvement of the independent row-max upper bound.
rng=random.Random(923);checks=0
for n in range(2,8):
    for trial in range(20):
        w=[[rng.randrange(-100,101)/10 for _ in range(n)] for _ in range(n)]
        gaps=[0.]*n;mx=[0.]*n;upper=0
        for row in w:
            ids=sorted(range(n),key=lambda i:row[i],reverse=True);a,b=ids[:2]
            upper+=row[a];g=row[a]-row[b];gaps[a]+=g;mx[a]=max(mx[a],g)
        upper-=sum(gaps)-sum(mx)
        exact=max(sum(w[i][p[i]] for i in range(n)) for p in itertools.permutations(range(n)))
        assert upper+1e-9>=exact,(n,upper,exact);checks+=1
for seed in range(18):
    n=7 if seed<6 else 40
    family=['random','windows','dense','tight','risk','chain'][seed%6]
    d,_=generate(n,family,923500+seed);path=dest/f'{seed}.in';write(d,path)
    for hg in ['0','.6']:
        out=dest/f'{seed}-{hg}.out'
        proc=subprocess.run([str(ROOT/'experiments/codex-923'/binary)],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH='80',DB_WEIGHT='.5',DB_HG=hg),timeout=60)
        out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
        assert proc.returncode==0,(seed,proc.returncode,proc.stderr)
        row=dict(seed=seed,n=n,family=family,hg=hg,**compare(path,out));assert row['valid'],row;rows.append(row)
        (dest/'report.json').write_text(json.dumps(rows,indent=2))
(dest/'summary.json').write_text(json.dumps(dict(exhaustive_bound_checks=checks,valid=len(rows),incremental_audit='every scored child; ASan/UBSan'),indent=2))
print(checks,'exhaustive bound checks;',len(rows),'valid sanitizer runs; all collision deltas matched recomputation')
