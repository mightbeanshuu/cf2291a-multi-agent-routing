from pathlib import Path
import sys,subprocess,os,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c912-float-pilot';dest.mkdir(exist_ok=True);rows=[]
for case in ['t01','t03','t05','t10','t15','t19','t23']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for exe in ['beam','beam-float']:
  run=subprocess.run([str(ROOT/'experiments/codex-912'/exe)],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_WIDTH='3000'),timeout=45)
  out=dest/f'{case}-{exe}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr);assert run.returncode==0,run.stderr
  row=dict(case=case,exe=exe,**compare(path,out),meta=json.loads(run.stderr));rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,exe,round(row['official_score'],6),row['meta']['seconds'],flush=True)
