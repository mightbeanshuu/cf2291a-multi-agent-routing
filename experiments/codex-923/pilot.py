from pathlib import Path
import argparse,os,sys,subprocess,resource,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
ap=argparse.ArgumentParser();ap.add_argument('--tag',default='priced');ap.add_argument('--cases',nargs='+',default=['nw9/d01','nw9/d14','nw9/d15','nw9/s10','nw9/s23']);ap.add_argument('--width',default='2000');args=ap.parse_args()
dest=ROOT/'results'/('c923-'+args.tag);dest.mkdir(exist_ok=True);rows=[]
configs=[('old',0,1,.45,4),('priced',1,1,0,0),('priced-bridge',1,1,0,4),('priced-hot',1,1.2,0,2),('blend',.75,1,.1,2)]
for case in args.cases:
 for name,aps,ht,phi,br in configs:
  path=ROOT/'benchmarks'/f'{case}.in';out=dest/f'{case.replace("/","-")}-{name}.out'
  before=resource.getrusage(resource.RUSAGE_CHILDREN)
  p=subprocess.run([str(ROOT/'experiments/codex-923/priced')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,FW=args.width,FAPS=str(aps),FHT=str(ht),FPHI=str(phi),FBR=str(br),FPASS='1'),timeout=90)
  after=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=after.ru_utime+after.ru_stime-before.ru_utime-before.ru_stime
  out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr)
  row=dict(case=case,name=name,cpu=cpu,returncode=p.returncode)
  if p.returncode==0:row.update(compare(path,out));assert row['valid'],row
  rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
totals={x[0]:sum(r.get('official_score',0) for r in rows if r['name']==x[0]) for x in configs}
summary=dict(totals=totals,valid=sum(r.get('valid',False) for r in rows));(dest/'summary.json').write_text(json.dumps(summary,indent=2));print(summary,flush=True)
