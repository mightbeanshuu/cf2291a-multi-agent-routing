from pathlib import Path
import os,subprocess,sys,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from local_judge import read_instance,judge
from official_check import compare
dest=ROOT/'results/c923-degree';dest.mkdir(exist_ok=True);rows=[]
for case in ['m9s/t01','m9s/t03','sp11/t10','sp11/t23']:
    path=ROOT/'benchmarks'/f'{case}.in';d=read_instance(path);tag=case.replace('/','-');unique={}
    for directory in (ROOT/'results').glob('c922-*'):
        for p in directory.glob(tag+'-*.out'):
            txt=p.read_text();r=judge(d,txt)
            if r['valid']:unique.setdefault(tuple(txt.split()),(r['score'],p))
    parents=sorted(unique.values(),reverse=True)[:16];assert parents
    listing=dest/f'{tag}.parents';listing.write_text('\n'.join(str(p) for _,p in parents)+'\n')
    for width in [1500,6000,18000]:
        out=dest/f'{tag}-{width}.out'
        p=subprocess.run([str(ROOT/'experiments/codex-923/degree')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH=str(width),DB_PARENTS=str(listing),DB_BAND='500',DB_K='24'),timeout=90)
        out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
        row=dict(case=case,width=width,parents=len(parents),parent_best=parents[0][0],code=p.returncode)
        if p.returncode==0:
            row.update(compare(path,out));assert row['valid'],row
            row['gain']=row['official_score']-row['parent_best'];row['meta']=json.loads(p.stderr)
        rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
(dest/'summary.json').write_text(json.dumps(dict(rows=rows,valid=sum(r.get('valid',False) for r in rows)),indent=2))
