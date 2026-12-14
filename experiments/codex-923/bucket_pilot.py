from pathlib import Path
import argparse,os,sys,subprocess,resource,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
ap=argparse.ArgumentParser();ap.add_argument('--tag',default='bucket');ap.add_argument('--cases',nargs='+',default=['nw9/d01','nw9/s10']);args=ap.parse_args()
dest=ROOT/'results'/('c923-'+args.tag);dest.mkdir(exist_ok=True);rows=[]
configs=[('base',0,2000),('group1',1,2000),('group2',2,2000),('group4',4,2000),('wide1',1,6000),('wide4',4,6000)]
for case in args.cases:
 for name,group,width in configs:
  path=ROOT/'benchmarks'/f'{case}.in';out=dest/f'{case.replace("/","-")}-{name}.out';before=resource.getrusage(resource.RUSAGE_CHILDREN)
  p=subprocess.run([str(ROOT/'experiments/codex-923/bucket')],input=path.read_bytes(),capture_output=True,env=dict(os.environ,FW=str(width),FGROUP=str(group),FHT='1',FPHI='.45',FBR='4',FPASS='1',FDBG='1'),timeout=90)
  after=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=after.ru_utime+after.ru_stime-before.ru_utime-before.ru_stime
  out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);row=dict(case=case,name=name,cpu=cpu,returncode=p.returncode)
  if p.returncode==0:row.update(compare(path,out));assert row['valid'],row
  rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
summary=dict(totals={c[0]:sum(r.get('official_score',0) for r in rows if r['name']==c[0]) for c in configs},valid=sum(r.get('valid',False) for r in rows))
(dest/'summary.json').write_text(json.dumps(summary,indent=2));print(summary,flush=True)
