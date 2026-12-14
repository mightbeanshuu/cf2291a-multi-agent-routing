from pathlib import Path
import os,sys,subprocess,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c924-lineage';dest.mkdir(exist_ok=True);rows=[]
for case in ['lp16/t01a','lp16/s10a','lp16/t17a','lp16/s23a']:
 inp=ROOT/'benchmarks'/f'{case}.in'
 for period,branches in [(0,4),(3,2),(5,2),(5,4),(8,4),(8,8)]:
  p=subprocess.run([str(ROOT/'experiments/codex-924/lineage')],input=inp.read_bytes(),env=dict(os.environ,DB_WIDTH='2000',DB_PERIOD=str(period),DB_BRANCHES=str(branches)),capture_output=True,timeout=120)
  out=dest/f'{case.replace("/","-")}-{period}-{branches}.out';out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,(case,period,branches,p.stderr)
  row=dict(case=case,period=period,branches=branches,**compare(inp,out),meta=json.loads(p.stderr));assert row['valid'],row;rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
