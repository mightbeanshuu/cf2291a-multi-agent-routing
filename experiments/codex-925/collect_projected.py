from pathlib import Path
import os,sys,subprocess,json,time,resource
H=Path(__file__).resolve().parent;ROOT=H.parents[1];sys.path.insert(0,str(ROOT));from official_check import compare
D=ROOT/'results/c925-projected';D.mkdir(exist_ok=True);rows=[]
train=['sp11/t10','sp11/t23','sp11/t30','sp11/t31','lps12/s10c','lps12/s23c','lps12/s30c','lps12/s31c']
hold=['sp11/t41','sp11/t42','sp11/t43','sp11/t44','lps12/s41c','lps12/s42c','lps12/s43c','lps12/s44c']
for split,cases in [('train',train),('hold',hold)]:
 for case in cases:
  stem=f'{split}-{case.replace("/","-")}';data=D/f'{stem}.jsonl';out=D/f'{stem}.out';inp=ROOT/'benchmarks'/f'{case}.in'
  if not data.exists():
   t=time.monotonic();p=subprocess.run([str(H/'capture-projected')],input=inp.read_bytes(),capture_output=True,env=dict(os.environ,MC_OUT=str(data),HV_W='1000',ROUTE_SECONDS='120'),timeout=150);assert p.returncode==0,p.stderr;out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
   print(split,case,round(time.monotonic()-t,3),flush=True)
  row=dict(case=case,split=split,samples=len(data.read_text().splitlines()),**compare(inp,out));assert row['valid'];rows.append(row);(D/'collect.json').write_text(json.dumps(rows,indent=2))
