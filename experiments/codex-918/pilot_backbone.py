from pathlib import Path
import os,sys,json,subprocess
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
folder=ROOT/'results/c918-backbone';folder.mkdir(exist_ok=True);rows=[]
for case in ['mirror7/t01','mirror7/t03','mirror7/t05','mirror7/t15','sparse5/t10','sparse5/t23']:
 path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-');ref=ROOT/'results/c918-rank'/f'{tag}-0.out';base=compare(path,ref)['official_score']
 for size,width in [(.15,300),(.3,300),(.3,1000),(.5,300),(.7,300)]:
  out=folder/f'{tag}-{size}-{width}.out'
  proc=subprocess.run([str(ROOT/'experiments/codex-918/backbone')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH=str(width),DB_FRACTION=str(size),DB_REF=str(ref),DB_SECONDS='2'),timeout=60)
  out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
  assert proc.returncode==0,proc.stderr
  row=dict(case=case,size=size,width=width,baseline=base,**compare(path,out),meta=json.loads(proc.stderr));assert row['valid'],row;rows.append(row)
  (folder/'report.json').write_text(json.dumps(rows,indent=2));print(case,size,width,round(row['official_score']-base,6),row['meta'],flush=True)
