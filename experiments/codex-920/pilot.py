import sys,json,os,subprocess,time,hashlib
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results'/('c920-'+(sys.argv[1] if len(sys.argv)>1 else 'pilot'));dest.mkdir(exist_ok=True)
width=sys.argv[2] if len(sys.argv)>2 else '600'
rows=[]
for case in ['t01','t03','t05','t10','t12','t15','t19','t23']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for auction in ['0','.5','1','1.5']:
  env=dict(os.environ,FB_W=width,FB_D1='128',FB_HT='.5',FB_HB='64',FB_AUCTION=auction)
  exe=ROOT/'experiments/codex-920/beam';start=time.monotonic()
  run=subprocess.run([str(exe)],input=path.read_bytes(),capture_output=True,env=env,timeout=45)
  out=dest/f'{case}-{auction}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr)
  assert run.returncode==0,run.stderr
  row=dict(case=case,auction=auction,wall=time.monotonic()-start,**compare(path,out));rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,auction,round(row['official_score'],6),round(row['wall'],3),flush=True)
print({a:sum(r['official_score'] for r in rows if r['auction']==a) for a in ['0','.5','1','1.5']})
