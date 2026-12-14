from pathlib import Path
import sys,subprocess,os,json
ROOT=Path(__file__).resolve().parents[3];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c912-twoended-pilot';dest.mkdir(exist_ok=True);rows=[]
for case in ['t01','t03','t05','t10','t15','t19','t23']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for chunk in [1,4,16,1000]:
  run=subprocess.run([str(ROOT/'experiments/codex-912/twoended/beam')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,TE_CHUNK=str(chunk),TE_W='400'),timeout=45)
  out=dest/f'{case}-{chunk}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr)
  if run.returncode: print(case,chunk,run.stderr.decode(),flush=True);continue
  row=dict(case=case,chunk=chunk,**compare(path,out),meta=json.loads(run.stderr));rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,chunk,round(row['official_score'],6),row['meta']['seconds'],row['valid'],flush=True)
print({w:sum(r['official_score'] for r in rows if r['chunk']==w) for w in [1,4,16,1000]})
