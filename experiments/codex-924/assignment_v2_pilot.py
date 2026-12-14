from pathlib import Path
import os,sys,subprocess,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c924-assignment-v2';dest.mkdir(exist_ok=True);rows=[]
for case in ['lp16/s10a','lp16/t01a','lp16/s23a']:
 inp=ROOT/'benchmarks'/f'{case}.in';order=ROOT/'claude-v8/lsra/ord'/f'{case.replace("/","_")}.ord'
 for reg,cw,lam in [(1.3,.5,.9),(1.3,.3,.9),(1.3,.75,.9),(1.6,.5,.9),(1.3,.5,.7),(1.3,.5,1.1)]:
  p=subprocess.run([str(ROOT/'experiments/codex-924/assignment-v2'),str(inp),str(order),'0','200'],env=dict(os.environ,TB_COST='2',TB_CW=str(cw),TB_LAM=str(lam),TB_CAP='1000000',TB_REG=str(reg)),capture_output=True,timeout=180)
  out=dest/f'{case.replace("/","-")}-{reg}-{cw}-{lam}.out';out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,(case,reg,cw,lam,p.stderr)
  row=dict(case=case,reg=reg,cw=cw,lam=lam,**compare(inp,out),meta=p.stderr.decode().strip());assert row['valid'],row;rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
