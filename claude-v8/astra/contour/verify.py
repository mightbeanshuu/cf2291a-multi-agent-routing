from pathlib import Path
import csv,subprocess,sys,statistics
C=Path('contour')
suite={int(t):Path('../../'+p+'.in') for t,p in map(str.split,open('../pred/suite.txt'))}
for tag in sys.argv[1:]:
 meta=next(a.split() for a in (C/'jobs.txt').read_text().splitlines() if a.startswith(tag+' '))
 a,b=map(int,meta[2].split('-'))
 assert meta[4]=='all' and b-a+1>=8
 keys={(Path(name).name,i,r) for name in ('sub',*meta[5:]) for i in suite for r in range(b-a+1)}
 count=len(keys)
 for row in csv.reader(open(C/'runs.csv')):
  t,arm,i,r,p=row
  if t!=tag:continue
  i=int(i);r=int(r);keys.remove((arm,i,r))
  out=C/'out'/f'{t}_{arm}_{i}_{r}.out'
  q=subprocess.check_output(['../../bin/local_scorer',suite[i],out],text=True)
  val=float(next(v.split()[1] for v in q.splitlines() if v.startswith('points:')))
  assert val>0 and abs(val-float(p))<1e-8,(arm,i,r)
 assert not keys,keys
 print(tag,count,'verified scores with the local scorer')
