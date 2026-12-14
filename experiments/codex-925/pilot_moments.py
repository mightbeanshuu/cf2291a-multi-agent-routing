from pathlib import Path
import os,sys,subprocess,json,resource,argparse,time
H=Path(__file__).resolve().parent;R=H.parents[1];sys.path.insert(0,str(R));from official_check import compare
ap=argparse.ArgumentParser();ap.add_argument('--tag',default='moments-pilot');ap.add_argument('--cases',nargs='+',default=['sp11/t10','sp11/t23','lps12/s10c','lps12/s23c']);ap.add_argument('--weights',nargs='+',default=['0','.1','.3','.6']);ap.add_argument('--width',default='2000');ap.add_argument('--clock',default='1');ap.add_argument('--depth',default='0');ap.add_argument('--end',default='100');a=ap.parse_args()
co=json.loads((R/'results/c925-projected/frozen-model.json').read_text())['coefficients'];os.environ['MC_COEF']=','.join(map(str,co))
D=R/'results'/('c925-'+a.tag);D.mkdir(exist_ok=True);rows=[]
for ci,case in enumerate(a.cases):
 inp=R/'benchmarks'/f'{case}.in'
 for weight in a.weights if ci%2==0 else a.weights[::-1]:
  stem=case.replace('/','-')+'-'+weight;out=D/(stem+'.out');env=dict(os.environ,MC_WEIGHT=weight,HV_W=a.width,ROUTE_CLOCK=a.clock,MC_DEPTH=a.depth,MC_END=a.end,ROUTE_SEED='2291')
  st=resource.getrusage(resource.RUSAGE_CHILDREN);t=time.monotonic();p=subprocess.run([str(H/'moments')],input=inp.read_bytes(),capture_output=True,env=env,timeout=30);en=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=en.ru_utime+en.ru_stime-st.ru_utime-st.ru_stime;out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,p.stderr
  row=dict(case=case,weight=weight,width=a.width,clock=a.clock,depth=a.depth,end=a.end,cpu=cpu,wall=time.monotonic()-t,**compare(inp,out));assert row['valid'];rows.append(row);(D/'report.json').write_text(json.dumps(rows,indent=2));print(row,flush=True)
summary={w:dict(score=sum(x['official_score'] for x in rows if x['weight']==w),cpu=sum(x['cpu'] for x in rows if x['weight']==w)) for w in a.weights};(D/'summary.json').write_text(json.dumps(summary,indent=2));print(summary,flush=True)
