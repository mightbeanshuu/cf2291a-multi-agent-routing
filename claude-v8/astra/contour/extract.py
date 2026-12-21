from pathlib import Path
import subprocess,os
D=Path('contour/features');D.mkdir(exist_ok=True)
for i,p in map(str.split,open('../pred/suite.txt')):
 if int(i) in (6,7,13,16,19,20,24):continue
 paths=[];seen=set()
 for t,b,count in [('hzbase','sub',16),('hzfull2','sub',16),('full1','stack',16),('c21v','stack',8),('c21e2','stack',8),('c21p1','stack',4),('hzbase','bp-final',16),('full1','m0',16)]:
  for r in range(count):
   f=Path(f'out/{t}_{b}_{i}_{r}.out')
   if f.exists() and f.read_bytes() not in seen:
    paths.append(str(f));seen.add(f.read_bytes())
 if len(paths)<2:continue
 idx=D/f'{i}.list';idx.write_text('\n'.join(paths)+'\n')
 with open('../../'+p+'.in') as fi,(D/f'{i}.txt').open('w') as fo:subprocess.run(['contour/suffix'],env=dict(os.environ,HISTORIES=str(idx)),stdin=fi,stdout=fo,check=True)
 print(i,len(paths),flush=True)
