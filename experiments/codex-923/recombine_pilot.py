from pathlib import Path
import subprocess,sys,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from local_judge import read_instance,judge
rows=[]
for case in ['m9s/t01','sp11/t10']:
    instance=ROOT/'benchmarks'/f'{case}.in';d=read_instance(instance);tag=case.replace('/','-')
    unique={}
    for directory in (ROOT/'results').glob('c922-*'):
        for p in directory.glob(tag+'-*.out'):
            text=p.read_text();r=judge(d,text)
            if r['valid']:unique.setdefault(tuple(text.split()),(r['score'],p))
    parents=sorted(unique.values(),reverse=True)[:16]
    assert len(parents)>=2
    record=dict(case=case,parents=[dict(score=s,path=str(p.relative_to(ROOT))) for s,p in parents])
    rows.append(record)
    dest=ROOT/'results/c923-recombination';dest.mkdir(exist_ok=True)
    (dest/'parents.json').write_text(json.dumps(rows,indent=2))
    print(case,'using',len(parents),'parents; best',parents[0][0],flush=True)
    cmd=[str(ROOT/'experiments/codex-917/.venv/bin/python'),str(ROOT/'experiments/codex-923/oracle_recombine.py'),str(instance.relative_to(ROOT)),str(parents[0][1].relative_to(ROOT)),
         '--tag','c923-recombine-'+tag,'--size','500','--seconds','90','--attempts','1','--band','128','--mode','window','--arc-files']
    cmd += [str(p.relative_to(ROOT)) for _,p in parents]
    subprocess.run(cmd,cwd=ROOT,check=True)
