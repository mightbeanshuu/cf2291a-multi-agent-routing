import json,os,subprocess,time
from benchmark import ROOT
from official_check import compare
folder=ROOT/'results/finalist-comparison';folder.mkdir(exist_ok=True);rows=[]
for path in sorted((ROOT/'benchmarks/promotion').glob('*.in')):
 for name,exe in [('optimized-dp','bin/user-optimized-dp'),('independent','bin/solver-next')]:
  out=folder/(path.stem+'-'+name+'.out');env=dict(os.environ,TL='4.45',SEED='281',ROUTE_SECONDS='4.45',ROUTE_SEED='281')
  t=time.perf_counter();proc=subprocess.run([str(ROOT/exe)],input=path.read_text(),text=True,capture_output=True,env=env,timeout=5);wall=time.perf_counter()-t
  out.write_text(proc.stdout);out.with_suffix('.stderr').write_text(proc.stderr);assert proc.returncode==0,proc.stderr
  row=dict(case=path.stem,config=name,wall=wall,**compare(path,out));rows.append(row);(folder/'report.json').write_text(json.dumps(rows,indent=2));print(path.stem,name,row['official_score'],round(wall,3),flush=True)
print({name:sum(r['official_score'] for r in rows if r['config']==name) for name in ('optimized-dp','independent')})
