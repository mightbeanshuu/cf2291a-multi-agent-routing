import sys,json,os,subprocess,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
mode=sys.argv[1];dest=ROOT/'results'/('c920-'+mode);dest.mkdir(exist_ok=True);rows=[]
cases=['t05','t12','t18','t25'] if mode=='mandatory' else ['t01','t03','t10','t15','t19','t23']
configs=[('base','0','0','1'),('mandatory','0','1','1'),('combined','1','1','4')] if mode=='mandatory' else [('base','0','0','1'),('one','1.5','0','1'),('four','1','0','4'),('eight','1','0','8')]
for case in cases:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for name,price,mandatory,iters in configs:
  env=dict(os.environ,FB_W='1200',FB_D1='128',FB_HT='.5',FB_HB='64',FB_AUCTION=price,FB_AUCTION_ITER=iters,FB_MANDATORY=mandatory,FB_DAG='1')
  start=time.monotonic();run=subprocess.run([str(ROOT/'experiments/codex-920/beam-iterative')],input=path.read_bytes(),capture_output=True,env=env,timeout=60)
  out=dest/f'{case}-{name}.out';out.write_bytes(run.stdout);out.with_suffix('.stderr').write_bytes(run.stderr)
  assert run.returncode==0,run.stderr
  row=dict(case=case,config=name,wall=time.monotonic()-start,**compare(path,out));rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(case,name,round(row['official_score'],6),round(row['wall'],3),flush=True)
print({name:sum(r['official_score'] for r in rows if r['config']==name) for name,*_ in configs})
