from pathlib import Path
import os,subprocess,sys,json,argparse
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
ap=argparse.ArgumentParser();ap.add_argument('--tag',default='agglomerate');ap.add_argument('--cases',nargs='+',default=['nw9/d01','nw9/s10']);ap.add_argument('--eta',nargs='+',default=['0','.25','.5','.75']);args=ap.parse_args()
dest=ROOT/'results'/('c924-'+args.tag);dest.mkdir(exist_ok=True);rows=[]
for case in args.cases:
    path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-')
    for eta in args.eta:
        out=dest/f'{tag}-{eta}.out'
        p=subprocess.run([str(ROOT/'experiments/codex-924/agglomerate')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,AC_ETA=eta),timeout=90)
        out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
        row=dict(case=case,eta=eta,code=p.returncode)
        if p.returncode==0:row.update(compare(path,out));assert row['valid'],row
        row['meta']=json.loads(p.stderr);rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
(dest/'summary.json').write_text(json.dumps(dict(valid=sum(r.get('valid',False) for r in rows),totals={e:sum(r.get('official_score',0) for r in rows if r['eta']==e) for e in args.eta}),indent=2))
