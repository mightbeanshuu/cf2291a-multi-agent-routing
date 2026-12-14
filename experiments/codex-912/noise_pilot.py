from pathlib import Path
import sys,subprocess,os,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c912-noise-pilot';dest.mkdir(exist_ok=True);rows=[]
for case in ['t01','t03','t05','t10','t15','t19','t23']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for amp in [0,.0001,.0003,.001]:
  for seed in ([17] if amp==0 else [17,271]):
   run=subprocess.run([str(ROOT/'experiments/codex-912/beam-noise')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,DB_NOISE=str(amp),DB_SEED=str(seed)),timeout=45)
   out=dest/f'{case}-{amp}-{seed}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr);assert run.returncode==0,run.stderr
   row=dict(case=case,amp=amp,seed=seed,**compare(path,out),meta=json.loads(run.stderr));rows.append(row)
   (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,amp,seed,round(row['official_score'],6),row['meta']['seconds'],flush=True)
