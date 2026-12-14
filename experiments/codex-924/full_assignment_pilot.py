from pathlib import Path
import os,sys,subprocess,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c924-assignment-full';dest.mkdir(exist_ok=True);rows=[]
for case in ['lp16/s10a','lp16/t01a','lp16/s23a']:
 inp=ROOT/'benchmarks'/f'{case}.in';order=ROOT/'claude-v8/lsra/ord'/f'{case.replace("/","_")}.ord'
 for width,cap in [(100,4),(400,4),(100,16),(100,1000000)]:
  p=subprocess.run([str(ROOT/'experiments/codex-924/limited-assignment'),str(inp),str(order),'0',str(width)],env=dict(os.environ,TB_COST='2',TB_CW='.5',TB_LAM='.9',TB_CAP=str(cap)),capture_output=True,timeout=180)
  out=dest/f'{case.replace("/","-")}-{width}-{cap}.out';out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,(case,width,cap,p.stderr)
  row=dict(case=case,width=width,cap=cap,**compare(inp,out),meta=p.stderr.decode().strip());assert row['valid'],row;rows.append(row)
  (dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
