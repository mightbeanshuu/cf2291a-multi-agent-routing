"""Exact-source default-deadline CPU, numeric edge, sample and budget audit."""
import hashlib,json,os,resource,subprocess,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
name=sys.argv[1] if len(sys.argv)>1 else 'solver-c920b'
dest=ROOT/'results'/(name+'-runtime');dest.mkdir(exist_ok=True)
source=ROOT/(name+'.cpp');snapshot=source.read_bytes();(dest/source.name).write_bytes(snapshot)
cases=[ROOT/'sample-1.in',ROOT/'sample-2.in']
cases+=sorted((ROOT/'benchmarks/exact-cost').glob('*.in'))
cases+=sorted((ROOT/'benchmarks').glob('080-budget-stress-*.in'))
cases+=sorted((ROOT/'benchmarks/edges').glob('*.in'))
rows=[]
for path in cases:
 env={k:v for k,v in os.environ.items() if not k.startswith('ROUTE_')};env['ROUTE_SEED']='2291'
 before=resource.getrusage(resource.RUSAGE_CHILDREN);start=time.perf_counter()
 run=subprocess.run([str(ROOT/'bin'/name)],input=path.read_text(),capture_output=True,text=True,timeout=10,env=env)
 wall=time.perf_counter()-start;after=resource.getrusage(resource.RUSAGE_CHILDREN)
 cpu=after.ru_utime+after.ru_stime-before.ru_utime-before.ru_stime
 out=dest/(path.stem+'.out');out.write_text(run.stdout);out.with_suffix('.stderr').write_text(run.stderr)
 assert run.returncode==0,run.stderr
 meta=json.loads(run.stderr);checked=compare(path,out)
 assert checked['valid'] and meta['valid'],(path,meta,checked)
 assert cpu<5,(path,cpu)
 if 'exact-budget' in path.name:assert meta['cost']==meta['budget']
 rows.append(dict(case=str(path.relative_to(ROOT)),wall=wall,cpu=cpu,**checked,telemetry=meta))
 (dest/'report.json').write_text(json.dumps(rows,indent=2)+'\n')
 print(path.name,checked['valid'],'CPU',round(cpu,4),'wall',round(wall,4),flush=True)
assert source.read_bytes()==snapshot
report=dict(source_sha256=hashlib.sha256(snapshot).hexdigest(),binary_sha256=hashlib.sha256((ROOT/'bin'/name).read_bytes()).hexdigest(),cases=len(rows),valid=sum(r['valid'] for r in rows),max_cpu=max(r['cpu'] for r in rows),max_wall=max(r['wall'] for r in rows))
(dest/'summary.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report),flush=True)
