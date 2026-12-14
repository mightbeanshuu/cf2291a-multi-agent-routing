from pathlib import Path
import sys,subprocess,os,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
folder=ROOT/'results/c915-stream';folder.mkdir(exist_ok=True);rows=[]
for case in ['t01','t03','t06','t10','t15','t19','t23','t05']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for factor in ['0','4','8','16']:
  run=subprocess.run([str(ROOT/'experiments/codex-915/stream')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH='3000',DB_STREAM=factor),timeout=30)
  out=folder/f'{case}-{factor}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr);assert run.returncode==0,run.stderr
  row=dict(case=case,factor=factor,**compare(path,out),meta=json.loads(run.stderr));rows.append(row)
  (folder/'report.json').write_text(json.dumps(rows,indent=2));print(case,factor,round(row['official_score'],6),row['meta'],flush=True)
