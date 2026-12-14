from pathlib import Path
import os,sys,json,subprocess
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
folder=ROOT/'results/c918-rank-iterate';folder.mkdir(exist_ok=True);rows=[]
for case in ['mirror7/t01','mirror7/t03','mirror7/t05','mirror7/t15','sparse5/t10','sparse5/t23']:
 path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-');ref=ROOT/'results/c918-rank'/f'{tag}-0.out';best=compare(path,ref)['official_score'];cpu=0
 for iteration in range(9):
  out=folder/f'{tag}-{iteration}.out';mix=[.5,.75,1][iteration%3] if iteration<8 else 0;width=1500 if iteration<8 else 12000
  proc=subprocess.run([str(ROOT/'experiments/codex-918/rank')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH=str(width),DB_MIX=str(mix),DB_REF=str(ref)),timeout=90)
  out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
  assert proc.returncode==0,proc.stderr
  row=dict(case=case,iteration=iteration,mix=mix,**compare(path,out),meta=json.loads(proc.stderr))
  if iteration<8:
   cpu+=row['meta']['seconds']
   if row['official_score']>best:best=row['official_score'];ref=out
  row.update(best=best,cumulative_cpu=cpu);rows.append(row);(folder/'report.json').write_text(json.dumps(rows,indent=2));print(case,iteration,round(row['official_score'],6),round(best,6),flush=True)
