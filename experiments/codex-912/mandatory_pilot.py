from pathlib import Path
import sys,subprocess,os,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c912-mandatory-pilot';dest.mkdir(exist_ok=True);rows=[]
for case in ['t01','t03','t05','t10','t12','t15','t19','t23']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for mand,win in [(0,0),(1,0),(0,1),(1,1),(2,1)]:
  run=subprocess.run([str(ROOT/'experiments/codex-912/beam-mandatory')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_MAND=str(mand),DB_WIN=str(win)),timeout=45)
  out=dest/f'{case}-{mand}-{win}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr);assert run.returncode==0,run.stderr
  row=dict(case=case,mand=mand,win=win,**compare(path,out),meta=json.loads(run.stderr));rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,mand,win,round(row['official_score'],6),row['meta']['seconds'],flush=True)
