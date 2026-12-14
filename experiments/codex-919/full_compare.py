from pathlib import Path
import os,sys,json,subprocess,time,hashlib,resource,argparse
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
ap=argparse.ArgumentParser();ap.add_argument('--baseline',default='baseline-scaled');ap.add_argument('--candidate',default='retro-gated-scaled');ap.add_argument('--tag',default='retro-gated-scaled');ap.add_argument('--cases',nargs='*');ap.add_argument('--seed',default='2291');ap.add_argument('--seconds',default='4.75');args=ap.parse_args()
folder=ROOT/'results'/('c919-'+args.tag);folder.mkdir(exist_ok=True);rows=[]
cases=args.cases or ['mirror7/t01','mirror7/t03','mirror7/t04','mirror7/t05','mirror7/t08','mirror7/t12','mirror7/t15','mirror7/t16','mirror7/t17','mirror7/t18','sparse5/t10','sparse5/t23']
names=[args.baseline,args.candidate]
(folder/'sources.json').write_text(json.dumps({n:hashlib.sha256((ROOT/'experiments/codex-919'/f'{n}.cpp').read_bytes()).hexdigest() for n in names},indent=2))
for i,case in enumerate(cases):
 path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-')
 for name in names[::(-1 if i%2 else 1)]:
  out=folder/f'{tag}-{name}.out';begin=time.perf_counter();before=resource.getrusage(resource.RUSAGE_CHILDREN)
  proc=subprocess.run([str(ROOT/'experiments/codex-919'/name)],input=path.read_bytes(),capture_output=True,env=dict(os.environ,ROUTE_SECONDS=args.seconds,ROUTE_SEED=args.seed),timeout=90)
  after=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=after.ru_utime+after.ru_stime-before.ru_utime-before.ru_stime;wall=time.perf_counter()-begin
  out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
  assert proc.returncode==0,proc.stderr
  row=dict(case=case,name=name,cpu=cpu,wall=wall,**compare(path,out));assert row['valid'],row;rows.append(row)
  (folder/'report.json').write_text(json.dumps(rows,indent=2));print(case,name,round(row['official_score'],6),round(cpu,3),flush=True)
pairs={c:{r['name']:r['official_score'] for r in rows if r['case']==c} for c in cases};d=[p[names[1]]-p[names[0]] for p in pairs.values()];summary=dict(gain=sum(d),wins=sum(x>1e-8 for x in d),ties=sum(abs(x)<=1e-8 for x in d),losses=sum(x< -1e-8 for x in d),valid=len(rows),max_cpu=max(r['cpu'] for r in rows),pairs=pairs);(folder/'summary.json').write_text(json.dumps(summary,indent=2));print(summary,flush=True)
