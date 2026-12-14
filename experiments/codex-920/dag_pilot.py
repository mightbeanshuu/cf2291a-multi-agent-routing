import sys,json,os,subprocess,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c920-dag';dest.mkdir(exist_ok=True);rows=[]
for case in ['t05','t12','t18','t25']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for dag,auction in [('0','0'),('1','0'),('1','1.5')]:
  env=dict(os.environ,FB_W='1200',FB_D1='128',FB_HT='.5',FB_HB='64',FB_AUCTION=auction,FB_DAG=dag)
  start=time.monotonic();run=subprocess.run([str(ROOT/'experiments/codex-920/beam')],input=path.read_bytes(),capture_output=True,env=env,timeout=60)
  out=dest/f'{case}-{dag}-{auction}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr)
  assert run.returncode==0,run.stderr
  row=dict(case=case,dag=dag,auction=auction,wall=time.monotonic()-start,**compare(path,out));rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,dag,auction,round(row['official_score'],6),round(row['wall'],3),flush=True)
