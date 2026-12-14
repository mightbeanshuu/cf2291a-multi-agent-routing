from pathlib import Path
import os,sys,json,subprocess
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
folder=ROOT/'results/c918-rank';rows=[]
cases=['mirror7/t01','mirror7/t03','mirror7/t05','mirror7/t15','sparse5/t10','sparse5/t23','clu1/t06','clu1/t19']
for case in cases:
 path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-');ref=folder/f'{tag}-0.out'
 for mix in [0,.25,.5,.75,1]:
  out=folder/f'{tag}-{mix}.out'
  proc=subprocess.run([str(ROOT/'experiments/codex-918/rank')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH='1500',DB_MIX=str(mix),**({'DB_REF':str(ref)} if mix else {})),timeout=60)
  out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
  row=dict(case=case,mix=mix,returncode=proc.returncode)
  if proc.returncode==0:row.update(compare(path,out));row['meta']=json.loads(proc.stderr)
  rows.append(row);(folder/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
