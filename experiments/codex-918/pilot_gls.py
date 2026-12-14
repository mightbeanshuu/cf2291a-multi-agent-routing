from pathlib import Path
import os,sys,json,subprocess
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
folder=ROOT/'results/c918-gls';folder.mkdir(exist_ok=True);rows=[]
for case in ['mirror7/t01','mirror7/t03','mirror7/t05','mirror7/t15','sparse5/t10','sparse5/t23','clu1/t06','clu1/t19']:
 path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-');ref=ROOT/'results/c918-rank'/f'{tag}-0.out';base=compare(path,ref)['official_score']
 for weight,cost in [(0,0),(.01,0),(.03,0),(.1,0),(.03,1)]:
  out=folder/f'{tag}-{weight}-{cost}.out'
  env=dict(os.environ,CS_LIMIT='2.0',CS_INIT=str(ref),CS_WC0='1',CS_WC1='1',CS_K='16',CS_BAND='96',GLS_WEIGHT=str(weight),GLS_COST=str(cost),GLS_STALL='4096')
  proc=subprocess.run([str(ROOT/'experiments/codex-918/gls')],input=path.read_bytes(),capture_output=True,env=env,timeout=60)
  out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
  assert proc.returncode==0,proc.stderr
  row=dict(case=case,weight=weight,cost=cost,baseline=base,**compare(path,out),meta=proc.stderr.decode());rows.append(row)
  (folder/'report.json').write_text(json.dumps(rows,indent=2));print(case,weight,cost,round(row['official_score']-base,6),proc.stderr.decode().splitlines()[-1],flush=True)
