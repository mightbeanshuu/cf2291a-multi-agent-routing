from pathlib import Path
from collections import defaultdict
from statistics import mean,stdev
from math import sqrt
from hashlib import sha256
import csv,sys
C=Path('contour')
tag,arm=sys.argv[1:3]
info=next(l.split() for l in (C/'jobs.txt').read_text().splitlines() if l.startswith(tag+' '))
assert info[4]=='all'
lo,hi=map(int,info[2].split('-'))
J=list(map(float,open('judge.txt').readlines()[1].split()[1:]))
d=defaultdict(dict)
for t,b,i,r,p in csv.reader(open(C/'runs.csv')):
 if t==tag:
  k=int(i),int(r)
  if k in d[b]:raise ValueError((b,k))
  d[b][k]=float(p)
bs=['sub']+(['bp-final'] if 'bp-final' in d else [])
I=range(1,26)
R=[r for r in range(hi-lo+1) if all((i,r) in d[b] for i in I for b in [*bs,arm])]
if len(R)!=hi-lo+1:raise SystemExit(f'Incomplete run, {len(R)}/{hi-lo+1} pairs')
def stats(vals):return mean(vals),stdev(vals)/sqrt(len(vals))
p=(C/(arm+'.cpp')).read_bytes()
lines=[f'# {tag}  •  {arm}', '',f'{len(R)} paired seeds from {lo} through {hi}, 25 local cases, 1.85 seconds per case, up to 3 jobs. Deltas use ana.py weights. Each standard error measures variation across paired seeds on this suite. It does not measure uncertainty across new inputs or judge machines.', '',f'Source is {len(p):,} bytes. SHA-256 `{sha256(p).hexdigest()}`.', '']
with (C/(tag+'.csv')).open('w') as f:
 w=csv.writer(f);w.writerow(['control','test','mean_delta','seed_se','wins','pairs'])
 for ref in bs:
  vals={i:[(d[arm][i,r]-d[ref][i,r])*J[i-1]/mean(d[ref][i,k] for k in R) for r in R] for i in I}
  total=[sum(q) for q in zip(*vals.values())]
  m,se=stats(total)
  lines+=['## Compared with '+ref,'',f'Total {m:+.4f} points (SE {se:.4f}). Better in {sum(x>0 for x in total)} of {len(total)} paired runs.','','| Test | Mean point change | SE | Wins |','|---:|---:|---:|---:|']
  for i,a in list(vals.items())+[('Total',total)]:
   avg,err=stats(a);wins=sum(x>0 for x in a)
   w.writerow([ref,i,avg,err,wins,len(R)]);lines.append(f'| {i} | {avg:+.4f} | {err:.4f} | {wins} |')
  lines+=['']
  print(tag,arm,ref,m,se)
(C/(tag+'.md')).write_text('\n'.join(lines)+'\n')
