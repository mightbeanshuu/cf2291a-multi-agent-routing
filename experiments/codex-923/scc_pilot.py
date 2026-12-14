from pathlib import Path
import os,subprocess,sys,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from local_judge import read_instance,judge
from official_check import compare
dest=ROOT/'results/c923-scc';dest.mkdir(exist_ok=True);rows=[]
for case in ['sp11/t10','sp11/t23','m9s/t01']:
    path=ROOT/'benchmarks'/f'{case}.in';d=read_instance(path);tag=case.replace('/','-')
    allparents=(ROOT/f'results/c923-union/{tag}.parents').read_text().splitlines()
    best=judge(d,Path(allparents[0]).read_text())['score']
    for count,width in [(3,500),(5,500),(len(allparents),500),(len(allparents),1500)]:
        listing=dest/f'{tag}-{count}.parents';listing.write_text('\n'.join(allparents[:count])+'\n')
        out=dest/f'{tag}-{count}-{width}.out'
        p=subprocess.run([str(ROOT/'experiments/codex-923/scc')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH=str(width),DB_PARENTS=str(listing),DB_BAND='500',DB_K='24'),timeout=90)
        out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
        row=dict(case=case,width=width,parents=count,parent_best=best,code=p.returncode)
        if p.returncode==0:
            row.update(compare(path,out));assert row['valid'],row
            row['gain']=row['official_score']-best;row['meta']=json.loads(p.stderr)
        rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
(dest/'summary.json').write_text(json.dumps(dict(rows=rows,valid=sum(r.get('valid',False) for r in rows)),indent=2))
