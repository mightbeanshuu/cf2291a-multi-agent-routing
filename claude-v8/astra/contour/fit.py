import collections,math,sys
from pathlib import Path
names='suffix drift paid incoming outgoing igap ogap idepth odepth lag cdf surv left right quota due unplaced blocked tight ready tightW tightP ahead cdfW conflicts noClaims tail lost'.split()
N=len(names)
def new():return [[0.]*N for _ in names]
groups=[new() for _ in range(4)]
for f in sorted(Path('contour/features').glob('*.txt')):
 t=int(f.stem)
 g=2+(t==23) if t in (10,23) else int(t%3==0)
 acc=groups[g];by=collections.defaultdict(list)
 for l in open(f):
  r,k,*x=map(float,l.split());by[k].append(x)
 for k,rows in by.items():
  mean=[sum(a)/len(a) for a in zip(*rows)]
  xs=[[a-b for a,b in zip(x,mean)] for x in rows]
  cols=list(zip(*xs))
  for i,a in enumerate(cols):
   for j in range(i+1):
    v=sum(x*y for x,y in zip(a,cols[j]))
    acc[i][j]+=v
    if i!=j:acc[j][i]+=v
def pred(C,ids):
 mat=[[C[i][j]+(.03*C[i][i]+10 if j==i else 0) for j in ids]+[C[i][0]] for i in ids]
 for i,row in enumerate(mat):
  q=row[i];row[:]=[x/q for x in row]
  for j,z in enumerate(mat):
   if i!=j:
    u=z[i];z[:]=[a-u*b for a,b in zip(z,row)]
 return {i:row[-1] for i,row in zip(ids,mat)}
def score(C,w):
 d={0:-1,**w}
 return 1-sum(v*z*C[i][j] for i,v in d.items() for j,z in d.items())/C[0][0]
for g,h in ((0,1),(1,0),(2,3),(3,2)):
 print('train',g,'hold',h)
 A=groups[g];B=groups[h]
 for ids in [[3,4,14],list(range(3,N)),[i for i in range(3,N) if i not in [9,10,18,20,21,22,23,27]]]:
  p=pred(A,ids)
  print('R2 %.3f %.3f'%(score(A,p),score(B,p)),' '.join('%s=%.2f'%(names[i],p[i]) for i in ids))
