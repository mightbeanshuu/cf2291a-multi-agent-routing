from pathlib import Path
import argparse,sys,time,json,random,math
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from local_judge import read_instance,judge
from official_check import compare
from ortools.sat.python import cp_model
p=argparse.ArgumentParser();p.add_argument('case');p.add_argument('order');p.add_argument('--tag',required=True);p.add_argument('--size',type=int,default=48);p.add_argument('--seconds',type=float,default=20);p.add_argument('--attempts',type=int,default=6);p.add_argument('--seed',type=int,default=917);p.add_argument('--band',type=int,default=0);p.add_argument('--arc-k',type=int,default=0);p.add_argument('--mode',choices=['window','scattered','several'],default='window');p.add_argument('--arc-files',nargs='+');a=p.parse_args()
d=read_instance(ROOT/a.case);best=[int(x)-1 for x in (ROOT/a.order).read_text().split()];n=d['n'];rng=random.Random(a.seed);dest=ROOT/'results'/a.tag;dest.mkdir(exist_ok=True);rows=[]
def text(od):return ' '.join(str(x+1) for x in od)+'\n'
base=judge(d,text(best));assert base['valid'];Q=base['Q'];S=d['S'];R=d['R'];O=[x[1] for x in d['agents']];PI=[x[2] for x in d['agents']];PO=[x[3] for x in d['agents']]
for attempt in range(a.attempts):
 init=judge(d,text(best));alpha=1/(Q+init['G']);k=min(a.size,n)
 if a.mode=='window':
  first=rng.randrange(n-k+1);free=set(range(first,first+k))
 elif a.mode=='scattered':free=set(rng.sample(range(n),k))
 else:
  free=set();sz=max(2,k//3)
  while len(free)<k:
   first=rng.randrange(n-sz+1);free.update(range(first,first+sz))
  free=set(sorted(free)[:k])
 blocks=[];starts=[];fixed=[];at=0
 while at<n:
  start=at;at+=1
  if start not in free:
   while at<n and at not in free:at+=1
  blocks.append(best[start:at]);starts.append(start);fixed.append(start not in free)
 z=len(blocks);lens=[len(b) for b in blocks];bo=[sum(O[u] for u in b) for b in blocks];bp=[sum(PI[u] for u in b) for b in blocks];owner={u:i for i,b in enumerate(blocks) for u in b}
 model=cp_model.CpModel();ps=[];lo=[];hi=[]
 for i,b in enumerate(blocks):
  l=max(d['windows'][u][0]-j for j,u in enumerate(b));r=min(d['windows'][u][1]-j for j,u in enumerate(b));l=max(0,l);r=min(n-lens[i],r)
  if a.band and not fixed[i]:l=max(l,starts[i]-a.band);r=min(r,starts[i]+a.band)
  if fixed[i]:l=r=starts[i]
  lo.append(l);hi.append(r);v=model.new_int_var(l,r,f'p{i}');ps.append(v);model.add_hint(v,starts[i])
 for u,v in d['edges']:
  i,j=owner[u],owner[v]
  if i!=j:model.add(ps[i]+lens[i]<=ps[j])
 arcs=[];terms=[];arcvars={};scale=100_000_000
 def reward(i,j):
  if i==z or j==z:return 0
  u,v=blocks[i][-1],blocks[j][0];return round(scale*(alpha*S[u][v]-.002*R[u][v]))
 allowed=set()
 if a.arc_files:
  for filename in a.arc_files:
   alt=[int(x)-1 for x in (ROOT/filename).read_text().split()]
   assert judge(d,text(alt))["valid"]
   for u,v in zip(alt,alt[1:]):
    if owner[u]!=owner[v]:allowed.add((owner[u],owner[v]))
  allowed.update((i,i+1) for i in range(z-1))
 if a.arc_k:
  for i in range(z):
   choices=[j for j in range(z) if i!=j and lo[i]+lens[i]<=hi[j] and hi[i]+lens[i]>=lo[j]]
   choices.sort(key=lambda j:reward(i,j),reverse=True)
   allowed.update((i,j) for j in choices[:a.arc_k]);allowed.add((i,i+1))
 for i in range(z+1):
  for j in range(z+1):
   if i==j:continue
   if i==z:
    if lo[j]>0:continue
   elif j==z:
    if hi[i]+lens[i]<n:continue
   elif lo[i]+lens[i]>hi[j] or hi[i]+lens[i]<lo[j]:continue
   elif (a.arc_k or a.arc_files) and (i,j) not in allowed:continue
   b=model.new_bool_var(f'e{i}_{j}');arcs.append((i,j,b));arcvars[i,j]=b
   if i==z:model.add(ps[j]==0).only_enforce_if(b)
   elif j==z:model.add(ps[i]+lens[i]==n).only_enforce_if(b)
   else:model.add(ps[j]==ps[i]+lens[i]).only_enforce_if(b);terms.append(reward(i,j)*b)
   model.add_hint(b,int((i==z and j==0) or (i==z-1 and j==z) or (i<z-1 and j==i+1)))
 model.add_circuit(arcs)
 internal=0
 for b in blocks:
  tok=d['L']
  for u in b:internal+=PI[u]*tok+O[u]*PO[u];tok+=O[u]
 # Each pair contributes exactly bo[first]*bp[second].
 cmin=internal;regterms=[]
 for i in range(z):
  for j in range(i+1,z):
   c1=bo[i]*bp[j];c2=bo[j]*bp[i];cmin+=min(c1,c2)
   if hi[i]+lens[i]<=lo[j]:
    extra=c1-min(c1,c2);cmin+=extra;continue
   if hi[j]+lens[j]<=lo[i]:
    extra=c2-min(c1,c2);cmin+=extra;continue
   before=model.new_bool_var(f'b{i}_{j}');model.add(ps[i]+lens[i]<=ps[j]).only_enforce_if(before);model.add(ps[j]+lens[j]<=ps[i]).only_enforce_if(before.Not());model.add_hint(before,1)
   inv=before.Not() if c1<=c2 else before;reg=abs(c1-c2);regterms.append(reg*inv);terms.append(-round(scale*reg/d['B'])*inv)
 model.add(sum(regterms)+cmin<=d['B']);model.maximize(sum(terms))
 solver=cp_model.CpSolver();solver.parameters.max_time_in_seconds=a.seconds;solver.parameters.num_search_workers=4;solver.parameters.random_seed=a.seed+attempt;solver.parameters.log_search_progress=False
 class Progress(cp_model.CpSolverSolutionCallback):
  def __init__(self):super().__init__();self.best_score=init['score'];self.count=0
  def on_solution_callback(self):
   self.count+=1
   seq=sorted(range(z),key=lambda i:self.value(ps[i]));route=[u for i in seq for u in blocks[i]]
   result=judge(d,text(route));assert result['valid'],result
   if result['score']>self.best_score+1e-9:
    self.best_score=result['score'];(dest/'live-best.out').write_text(text(route))
    print(dict(solution=self.count,wall=self.wall_time,score=result['score'],gain=result['score']-init['score']),flush=True)
 progress=Progress()
 print(dict(phase='solve',blocks=z,arcs=len(arcs),variables=len(model.proto.variables),seconds=a.seconds),flush=True)
 begin=time.monotonic();status=solver.solve(model,progress);elapsed=time.monotonic()-begin;row=dict(attempt=attempt,blocks=z,mode=a.mode,free=sorted(free),status=solver.status_name(status),wall=elapsed,baseline=init['score'],bound=solver.best_objective_bound)
 if status in [cp_model.OPTIMAL,cp_model.FEASIBLE]:
  sequence=sorted(range(z),key=lambda i:solver.value(ps[i]));od=[u for i in sequence for u in blocks[i]];out=dest/f'{attempt}.out';out.write_text(text(od));j=judge(d,text(od));assert j['valid'],j;row.update(compare(ROOT/a.case,out),objective=solver.objective_value,gain=j['score']-init['score'])
  if j['score']>init['score']+1e-8:best=od
 else:row['gain']=None
 rows.append(row);(dest/'report.json').write_text(json.dumps(rows,indent=2));print({k:v for k,v in row.items() if k!='free'},flush=True)
(dest/'best.out').write_text(text(best));j=judge(d,text(best));summary=dict(initial=base['score'],final=j['score'],gain=j['score']-base['score'],attempts=len(rows),valid=compare(ROOT/a.case,dest/'best.out'));(dest/'summary.json').write_text(json.dumps(summary,indent=2));print(summary,flush=True)
