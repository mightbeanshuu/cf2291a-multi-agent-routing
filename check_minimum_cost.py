"""Independent recursive cost oracle; constrains B to its exact optimum."""
import functools,json,os,subprocess
from pathlib import Path
from benchmark import ROOT,generate,write
from official_check import compare

def optimum(d):
 n=d['n'];full=(1<<n)-1;pred=[0]*n;sums=[0]*(full+1)
 for u,v in d['edges']:pred[v]|=1<<u
 for mask in range(1,full+1):bit=mask&-mask;sums[mask]=sums[mask^bit]+d['agents'][bit.bit_length()-1][1]
 parent={}
 @functools.lru_cache(None)
 def solve(mask):
  if mask==full:return 0
  k=bin(mask).count('1');best=10**30;tok=d['L']+sums[mask]
  for u in range(n):
   if mask>>u&1 or pred[u]&mask!=pred[u] or not d['windows'][u][0]<=k<=d['windows'][u][1]:continue
   q,o,pi,po=d['agents'][u];v=pi*tok+po*o+solve(mask|1<<u)
   if v<best:best=v;parent[mask]=u
  return best
 value=solve(0);a=[];mask=0
 while mask!=full:u=parent[mask];a.append(u);mask|=1<<u
 return value,a

if __name__=='__main__':
 folder=ROOT/'benchmarks/exact-cost';folder.mkdir(exist_ok=True);dest=ROOT/'results'/os.environ.get('VERIFY_TAG','exact-cost');dest.mkdir(exist_ok=True);rows=[]
 for k,n in enumerate((11,14,16,18)):
  d,_=generate(n,'dense',94103+k);d['B'],w=optimum(d);path=folder/f'{n}-exact-budget.in';write(d,path);path.with_suffix('.witness').write_text(' '.join(str(u+1) for u in w))
  proc=subprocess.run([str(ROOT/os.environ.get('VERIFY_EXE','bin/solver-lns'))],input=path.read_text(),text=True,capture_output=True,env=dict(os.environ,ROUTE_SECONDS='1.2'),timeout=5)
  assert proc.returncode==0,proc.stderr
  out=dest/(path.stem+'.out');out.write_text(proc.stdout);meta=json.loads(proc.stderr);check=compare(path,out)
  assert check['valid'] and meta['cost']==d['B'] and meta['cost_optimal_start'],(meta,check)
  rows.append(dict(case=path.stem,minimum_cost=d['B'],**check));print(rows[-1],flush=True)
 (dest/'report.json').write_text(json.dumps(rows,indent=2))
