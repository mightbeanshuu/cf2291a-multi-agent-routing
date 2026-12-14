from pathlib import Path
import os,sys,json,subprocess
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
folder=ROOT/'results/c918-reinforce';folder.mkdir(exist_ok=True);rows=[]
for case in ['mirror7/t01','mirror7/t03','mirror7/t05','mirror7/t15','sparse5/t10','sparse5/t23']:
 path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-');ref=ROOT/'results/c918-rank'/f'{tag}-0.out';base=compare(path,ref)['official_score']
 for fraction,weight in [(1,-.25),(1,-1),(1,-3),(1,-8),(.25,-3)]:
  out=folder/f'{tag}-{fraction}-{weight}.out'
  proc=subprocess.run([str(ROOT/'experiments/codex-918/edge')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH='1500',DB_REF=str(ref),DB_FRACTION=str(fraction),DB_PENALTY=str(weight)),timeout=60)
  out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
  assert proc.returncode==0,proc.stderr
  row=dict(case=case,fraction=fraction,weight=weight,baseline=base,**compare(path,out),meta=json.loads(proc.stderr));rows.append(row)
  (folder/'report.json').write_text(json.dumps(rows,indent=2));print(case,fraction,weight,round(row['official_score']-base,6),row['meta'],flush=True)
