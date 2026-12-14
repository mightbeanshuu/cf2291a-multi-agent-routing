from pathlib import Path
import os,sys,json,subprocess
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
folder=ROOT/'results/c918-balance';folder.mkdir(exist_ok=True);rows=[]
for case in ['mirror7/t01','mirror7/t03','mirror7/t05','mirror7/t15','sparse5/t10','sparse5/t23','clu1/t06','clu1/t19']:
 path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-')
 for weight in [0,-1,-.5,.5,1]:
  out=folder/f'{tag}-{weight}.out'
  proc=subprocess.run([str(ROOT/'experiments/codex-918/balance')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH='1500',DB_WEIGHT=str(weight)),timeout=60)
  out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
  assert proc.returncode==0,proc.stderr
  row=dict(case=case,weight=weight,**compare(path,out),meta=json.loads(proc.stderr));rows.append(row)
  (folder/'report.json').write_text(json.dumps(rows,indent=2));print(case,weight,round(row['official_score'],6),row['meta'],flush=True)
