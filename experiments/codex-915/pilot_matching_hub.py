from pathlib import Path
import sys,subprocess,os,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
folder=ROOT/'results/c915-matching-hub';folder.mkdir(exist_ok=True);rows=[]
for case in ['t01','t03','t06','t10','t15','t19','t23','t05']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for hg in ['0','.3','.6']:
  run=subprocess.run([str(ROOT/'experiments/codex-915/matching')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,MB_WIDTH='80',MB_HG=hg),timeout=40)
  out=folder/f'{case}-{hg}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr)
  row=dict(case=case,hg=hg,code=run.returncode)
  if run.returncode==0:row.update(compare(path,out),meta=json.loads(run.stderr))
  else:row['error']=run.stderr.decode()
  rows.append(row);(folder/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
