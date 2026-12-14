from pathlib import Path
import os,subprocess,sys,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c924-contraction-beam';dest.mkdir(exist_ok=True);rows=[]
for case in ['nw9/d01','nw9/s10']:
    path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-')
    for width,ht,hg in [(8,.5,0),(8,.5,.5),(8,.5,1),(32,.5,.5),(32,.25,.5),(32,0,0)]:
        out=dest/f'{tag}-{width}-{ht}-{hg}.out'
        p=subprocess.run([str(ROOT/'experiments/codex-924/contraction-beam')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,CB_WIDTH=str(width),CB_HT=str(ht),CB_HG=str(hg)),timeout=180)
        out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,p.stderr
        row=dict(case=case,width=width,ht=ht,hg=hg,**compare(path,out),meta=json.loads(p.stderr));assert row['valid'],row;rows.append(row)
        (dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
(dest/'summary.json').write_text(json.dumps(dict(valid=len(rows),best={c:max(r['official_score'] for r in rows if r['case']==c) for c in ['nw9/d01','nw9/s10']}),indent=2))
