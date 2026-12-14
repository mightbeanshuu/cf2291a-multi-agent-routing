from pathlib import Path
import sys,subprocess,os,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c912-reinsert-pilot';dest.mkdir(exist_ok=True);rows=[]
for case in ['t01','t03','t05','t10','t15','t19','t23']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in';ref=ROOT/'results/c912-dynamic-pilot'/f'{case}-0.out'
 baseline=compare(path,ref)['official_score']
 for k in [6,8,10]:
  run=subprocess.run([str(ROOT/'experiments/codex-912/reinsert')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,REF_ORDER=str(ref),RI_K=str(k),RI_SECONDS='3'),timeout=20)
  out=dest/f'{case}-{k}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr);assert run.returncode==0,run.stderr
  row=dict(case=case,k=k,baseline=baseline,**compare(path,out),meta=json.loads(run.stderr));rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,k,round(row['official_score']-baseline,6),row['meta'],row['valid'],flush=True)
print({k:sum(r['official_score']-r['baseline'] for r in rows if r['k']==k) for k in [6,8,10]})
