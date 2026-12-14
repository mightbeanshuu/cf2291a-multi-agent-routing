import sys,json,os,subprocess,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c920-incoming';dest.mkdir(exist_ok=True);rows=[]
for case in ['t01','t03','t10','t15','t19','t23']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for outp,inp in [('1.5','0'),('0','1.5'),('1','1')]:
  env=dict(os.environ,FB_W='1200',FB_D1='128',FB_HT='.5',FB_HB='64',FB_AUCTION=outp,FB_AUCTION_IN=inp,FB_DAG='1')
  start=time.monotonic();run=subprocess.run([str(ROOT/'experiments/codex-920/beam')],input=path.read_bytes(),capture_output=True,env=env,timeout=60)
  out=dest/f'{case}-{outp}-{inp}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr)
  assert run.returncode==0,run.stderr
  row=dict(case=case,outgoing=outp,incoming=inp,wall=time.monotonic()-start,**compare(path,out));rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,outp,inp,round(row['official_score'],6),round(row['wall'],3),flush=True)
