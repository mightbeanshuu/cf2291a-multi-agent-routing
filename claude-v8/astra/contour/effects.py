import csv,statistics as st,math,collections as co,sys
from pathlib import Path
C=Path('contour')
tags=sys.argv[1:]
J=[list(map(float,[x.split()[1] for x in f.read_text().splitlines()[1:] if x and x.split()[0].isdigit()])) for f in Path('../../results/official-stack').glob('*.txt')]
j=[st.mean(a) for a in zip(*J)]
for tag in tags:
 info=next(a for a in (C/'jobs.txt').read_text().splitlines() if a.startswith(tag+' ')).split()
 r0,r1=map(int,info[2].split('-'));ids=set(range(1,26)) if info[4]=='all' else set(map(int,info[4].split(',')))
 A=co.defaultdict(dict);B='sub'
 for t,b,i,r,x in csv.reader(open(C/'runs.csv')):
  if tag==t:A[b][int(r),int(i)]=float(x)
 for b in sorted(A):
  if b==B:continue
  R=[r for r in range(r1-r0+1) if all((r,i) in A[a] for a in [B,b] for i in ids)]
  if not R:continue
  print(tag,b,len(R))
  for k,ii in [('all',ids),('treated',ids&({10,23} if b=='sp22' else set(range(1,26))-{6,7,13,16,19,20,24})),('sparse',ids&{10,23}),('dense+plant',ids-{6,7,10,13,16,19,20,23,24})]:
   ds=[sum((A[b][r,i]-A[B][r,i])*j[i-1]/st.mean(A[B][v,i] for v in R) for i in ii) for r in R]
   print(k,'%+.4f SE %.4f wins %d/%d'%(st.mean(ds),st.stdev(ds)/math.sqrt(len(ds)) if len(ds)>1 else float('nan'),sum(x>0 for x in ds),len(ds)))
