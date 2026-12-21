from pathlib import Path
import hashlib,sys,os
seen=set();ins=[]
def signature(p):
 return hashlib.sha256(Path('../../'+p+'.in').read_bytes()).digest()
for l in open('../pred/suite.txt'):seen.add(signature(l.split()[1]))
for i in [1,2,3,4,5,8,11,12,14,15,17,18,21,25]:
 for p in [f'benchmarks/lpd10/t{i:02d}a',f'benchmarks/mirror9/t{i:02d}',f'benchmarks/mirror7/t{i:02d}']:
  if not Path('../../'+p+'.in').exists():continue
  key=signature(p)
  if key in seen:continue
  seen.add(key);ins.append(p)
for p in ['claude-v8/faith/copies/a09_3','claude-v8/faith/copies/a09_4','claude-v8/faith/copies/a22_3','claude-v8/faith/copies/a22_4']:
 if signature(p) not in seen:ins.append(p)
print(len(ins),'distinct additional dense and planted files',flush=True)
Path('contour/hold-dense.txt').write_text('\n'.join(ins)+'\n')
if len(sys.argv)>1:
 os.environ['INSTS']=','.join(ins)
 exec(Path('contour/hold.py').read_text().replace("i.split('/')[-1]","i.replace('/','_')"))
