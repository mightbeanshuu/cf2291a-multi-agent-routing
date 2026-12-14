from pathlib import Path
import os,sys,subprocess,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c924-assignment-check';dest.mkdir(exist_ok=True);rows=[]
for name in ['linear','limited']:
 for case in ['sp11/t10','lp16/s10a','lp16/t01a']:
  inp=ROOT/'benchmarks'/f'{case}.in';order=ROOT/'claude-v8/lsra/ord'/f'{case.replace("/","_")}.ord';n=int(inp.read_text().split()[0])
  for tail,cap in [(40,2),(100,8),(150,1000000)]:
   p=subprocess.run([str(ROOT/f'experiments/codex-924/{name}-assignment-check'),str(inp),str(order),str(n-tail),'40'],env=dict(os.environ,TB_COST='2',TB_CW='.5',TB_LAM='.9',TB_CAP=str(cap),TB_K='24',ASAN_OPTIONS='detect_leaks=0'),capture_output=True,timeout=120)
   out=dest/f'{case.replace("/","-")}-{name}-{tail}-{cap}.out';out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,(name,case,tail,cap,p.stderr)
   row=dict(case=case,name=name,tail=tail,cap=cap,**compare(inp,out),meta=p.stderr.decode().strip());assert row['valid'],row;rows.append(row)
   (dest/'report.json').write_text(json.dumps(rows,indent=2));print(name,case,tail,cap,'OK',flush=True)
