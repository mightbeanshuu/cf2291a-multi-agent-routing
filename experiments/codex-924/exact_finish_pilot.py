from pathlib import Path
import os,sys,subprocess,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c924-exact-finish';dest.mkdir(exist_ok=True);rows=[]
for case in ['lp16/t01a','lp16/s10a','lp16/t17a','lp16/s23a','lp16/t15a','lp16/t03a']:
 inp=ROOT/'benchmarks'/f'{case}.in'
 for gf in [.9,.8]:
  for exact in [0,1]:
   p=subprocess.run([str(ROOT/'experiments/codex-924/exact-finish')],input=inp.read_bytes(),env=dict(os.environ,DB_WIDTH='2500',DB_FINAL=str(exact),DB_GF=str(gf)),capture_output=True,timeout=120)
   out=dest/f'{case.replace("/","-")}-{gf}-{exact}.out';out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,(case,gf,exact,p.stderr)
   row=dict(case=case,gf=gf,exact=exact,**compare(inp,out),meta=json.loads(p.stderr));assert row['valid'],row;rows.append(row)
   (dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
