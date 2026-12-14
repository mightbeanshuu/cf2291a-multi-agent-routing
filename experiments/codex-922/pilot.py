from pathlib import Path
import argparse, hashlib, json, os, subprocess, sys

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT))
from official_check import compare

ap=argparse.ArgumentParser()
ap.add_argument('--binary',default='backup')
ap.add_argument('--tag',default='backup')
ap.add_argument('--width',default='1500')
ap.add_argument('--weights',nargs='+',default=['0','0.1','0.25','0.5'])
ap.add_argument('--cases',nargs='+',default=['mirror7/t01','mirror7/t03','mirror7/t05','mirror7/t15','sparse5/t10','sparse5/t23'])
args=ap.parse_args()
folder=ROOT/'results'/('c922-'+args.tag)
folder.mkdir(exist_ok=True)
exe=ROOT/'experiments/codex-922'/args.binary
(folder/'config.json').write_text(json.dumps(dict(vars(args),binary_sha256=hashlib.sha256(exe.read_bytes()).hexdigest()),indent=2))
rows=[]
for case in args.cases:
    path=ROOT/'benchmarks'/f'{case}.in'
    for weight in args.weights:
        out=folder/f'{case.replace("/","-")}-{weight}.out'
        proc=subprocess.run([str(exe)],input=path.read_bytes(),capture_output=True,
            env=dict(os.environ,DB_WIDTH=args.width,DB_WEIGHT=weight),timeout=120)
        out.write_bytes(proc.stdout)
        out.with_suffix('.stderr').write_bytes(proc.stderr)
        assert proc.returncode==0,(case,weight,proc.stderr)
        row=dict(case=case,weight=weight,**compare(path,out),meta=json.loads(proc.stderr))
        assert row['valid'],row
        rows.append(row)
        (folder/'report.json').write_text(json.dumps(rows,indent=2))
        print(case,weight,round(row['official_score'],6),row['meta'],flush=True)
totals={w:sum(r['official_score'] for r in rows if r['weight']==w) for w in args.weights}
summary=dict(totals=totals,gains={w:t-totals[args.weights[0]] for w,t in totals.items()},valid=len(rows))
(folder/'summary.json').write_text(json.dumps(summary,indent=2))
print(summary,flush=True)
