from pathlib import Path
import os,sys,subprocess,resource,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
dest=ROOT/'results/c923-composite';dest.mkdir(exist_ok=True);rows=[]
for case in ['nw9/d01','nw9/s10']:
 for weight in ['0','.25','.5','1']:
  path=ROOT/'benchmarks'/f'{case}.in';out=dest/f'{case.replace("/","-")}-{weight}.out';before=resource.getrusage(resource.RUSAGE_CHILDREN)
  p=subprocess.run([str(ROOT/'experiments/codex-923/composite')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,FW='500',FDFR=weight,FHT='1',FPHI='.45',FBR='4',FPASS='1',FPRE='8',FDBG='1'),timeout=90)
  after=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=after.ru_utime+after.ru_stime-before.ru_utime-before.ru_stime
  out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);row=dict(case=case,weight=weight,cpu=cpu,returncode=p.returncode)
  if p.returncode==0:row.update(compare(path,out));assert row['valid'],row
  rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
(dest/'summary.json').write_text(json.dumps({'valid':sum(r.get('valid',False) for r in rows),'rows':rows},indent=2))
