from pathlib import Path
import sys,subprocess,os,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT));from official_check import compare
folder=ROOT/'results/c914-insertion';rows=[]
for case in ['t01','t03','t06','t10','t15','t19','t23']:
 path=ROOT/'benchmarks/mirror7'/f'{case}.in'
 for width in [200,1000]:
  p=subprocess.run([str(ROOT/'experiments/codex-914/insertion')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,IB_WIDTH=str(width)),timeout=30)
  out=folder/f'{case}-{width}.out';out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
  row=dict(case=case,width=width,returncode=p.returncode)
  if p.returncode==0:row.update(compare(path,out),meta=json.loads(p.stderr))
  else:row['error']=p.stderr.decode()
  rows.append(row);(folder/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
