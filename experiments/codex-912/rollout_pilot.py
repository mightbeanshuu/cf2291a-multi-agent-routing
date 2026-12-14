from pathlib import Path
import sys,subprocess,os,json,time
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c912-rollout-pilot';dest.mkdir(exist_ok=True);rows=[]
for case in ['t01','t03','t05','t10','t15','t19','t23']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in';ref=ROOT/'results/c912-dynamic-pilot'/f'{case}-0.out'
 for weight in ['0','.1','.3','.6']:
  start=time.monotonic();run=subprocess.run([str(ROOT/'experiments/codex-912/beam-rollout')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_REF=str(ref),REF_PI='0',REF_PC='0',REF_ROLL=weight),timeout=45)
  out=dest/f'{case}-{weight}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr);assert run.returncode==0,run.stderr
  row=dict(case=case,weight=weight,wall=time.monotonic()-start,**compare(path,out),meta=json.loads(run.stderr));rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,weight,round(row['official_score'],6),row['meta']['seconds'],flush=True)
print({w:sum(r['official_score'] for r in rows if r['weight']==w) for w in ['0','.1','.3','.6']})
