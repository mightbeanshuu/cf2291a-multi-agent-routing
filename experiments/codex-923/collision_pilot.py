from pathlib import Path
import os,subprocess,sys,json,argparse
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
ap=argparse.ArgumentParser();ap.add_argument('--tag',default='pilot');ap.add_argument('--width',default='300');ap.add_argument('--weights',nargs='+',default=['0','.5','1']);ap.add_argument('--cases',nargs='+',default=['lp16/t01a','lp16/t17a','lp16/s10a','lp16/s23a']);ap.add_argument('--binary',default='collision');args=ap.parse_args()
dest=ROOT/f'results/c923-collision-{args.tag}';dest.mkdir(exist_ok=True);rows=[]
for case in args.cases:
    path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-')
    for weight in args.weights:
        out=dest/f'{tag}-{weight}.out'
        p=subprocess.run([str(ROOT/'experiments/codex-923'/args.binary)],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH=args.width,DB_WEIGHT=weight),timeout=180)
        out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
        row=dict(case=case,weight=weight,width=args.width,code=p.returncode)
        if p.returncode==0:
            row.update(compare(path,out));assert row['valid'],row
            row['meta']=json.loads(p.stderr)
        rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
totals={w:sum(r.get('official_score',0) for r in rows if r['weight']==w) for w in args.weights}
(dest/'summary.json').write_text(json.dumps(dict(totals=totals,valid=sum(r.get('valid',False) for r in rows)),indent=2));print(totals,flush=True)
