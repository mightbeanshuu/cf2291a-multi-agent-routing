from pathlib import Path
import os,sys,subprocess,json,resource,time
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c924-t6-exact';dest.mkdir(exist_ok=True);rows=[]
cases=['lp16/t01a','lp16/s10a','lp16/t17a','lp16/s23a','lp16/t15a','lp16/t03a','lpd10/t01c','lps12/s30c','mirror7/t10','mirror7/t23']
for ci,case in enumerate(cases):
 inp=ROOT/'benchmarks'/f'{case}.in'
 if not inp.exists():continue
 for name in (['base','exact'] if ci%2==0 else ['exact','base']):
  start=resource.getrusage(resource.RUSAGE_CHILDREN);ts=time.monotonic()
  p=subprocess.run([str(ROOT/f'experiments/codex-924/t6-{name}')],input=inp.read_bytes(),env=dict(os.environ,HV_W='2500',ROUTE_SEED='2291'),capture_output=True,timeout=30)
  end=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=end.ru_utime+end.ru_stime-start.ru_utime-start.ru_stime
  out=dest/f'{case.replace("/","-")}-{name}.out';out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,(case,name,p.stderr)
  row=dict(case=case,name=name,cpu=cpu,wall=time.monotonic()-ts,**compare(inp,out));assert row['valid'],row;rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
