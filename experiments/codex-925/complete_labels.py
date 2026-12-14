from pathlib import Path
import os,sys,subprocess,json,time,math,resource
H=Path(__file__).resolve().parent;R=H.parents[1];sys.path.insert(0,str(R));from official_check import compare
D=R/'results/c925-completions';D.mkdir(exist_ok=True);rows=[];start=time.monotonic()
for split in ['train','hold']:
 for src in sorted((R/'results/c925-cost2').glob(split+'-*.jsonl')):
  stem=src.stem;case=stem[len(split)+1:].replace('-', '/',1);inp=R/'benchmarks'/f'{case}.in';payload=inp.read_bytes();states=[json.loads(x) for x in src.read_text().splitlines()];depths=sorted(set(s['depth'] for s in states))[1::2]
  for depth in depths:
   ss=[s for s in states if s['depth']==depth]
   for idx in range(0,len(ss),2):
    state=ss[idx];out=D/f'{stem}-{depth}-{idx}.out';meta=out.with_suffix('.json')
    if meta.exists():row=json.loads(meta.read_text());rows.append(row);continue
    r0=resource.getrusage(resource.RUSAGE_CHILDREN);t=time.monotonic();p=subprocess.run([str(H/'complete')],input=payload,capture_output=True,env=dict(os.environ,HV_W='600',MC_PREFIX=','.join(map(str,state['prefix'])),ROUTE_CLOCK='.5',ROUTE_SEED='2291'),timeout=30);r1=resource.getrusage(resource.RUSAGE_CHILDREN);assert p.returncode==0,(case,depth,p.stderr)
    out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);order=[int(x)-1 for x in p.stdout.split()];assert order[:depth]==state['prefix'],(case,depth,'prefix mismatch')
    row=dict(case=case,split=split,depth=depth,idx=idx,features=state['features'],cpu=r1.ru_utime+r1.ru_stime-r0.ru_utime-r0.ru_stime,wall=time.monotonic()-t,**compare(inp,out));assert row['valid'];row['label']=math.log(row['official_score']);meta.write_text(json.dumps(row,indent=2));rows.append(row)
  (D/'report.json').write_text(json.dumps(rows,indent=2));print(split,case,len(rows),'labels',round(time.monotonic()-start,1),'seconds',flush=True)
print('DONE',len(rows),flush=True)
