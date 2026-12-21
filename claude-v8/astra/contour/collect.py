from pathlib import Path
import subprocess,os
D=Path('contour/traces');D.mkdir(exist_ok=True)
jobs=[(int(i),'../../'+p+'.in','out/dg16w_bigw+WMAX=200000_'+i+'_0.out') for i,p in map(str.split,open('../pred/suite.txt')) if int(i) not in (6,7,13,16,19,20,24)]
for i,p in enumerate('benchmarks/mirror7/t10 benchmarks/mirror7/t23 benchmarks/ms7e/t10_e1 benchmarks/ms7e/t10_e2 benchmarks/ms7e/t23_e1 benchmarks/ms7e/t23_e2 benchmarks/lp16/s10a benchmarks/lp16/s10b benchmarks/lp16/s23a benchmarks/lp16/s23b claude-v8/sp2/gs10a_.05 claude-v8/sp2/gs23a_.05'.split()):
 jobs.append((i+30,'../../'+p+'.in','out/hzhold2_0_'+p.replace('/','_')+'_0.out'))
for i,p,o in jobs:
 fn=D/f'{i}.dat'
 with open(p) as fi,fn.open('w') as fo:
  q=subprocess.run(['contour/replay'],env=dict(os.environ,REPLAY=o),stdin=fi,stdout=fo)
 print(i,q.returncode,fn.stat().st_size,flush=True)
 if q.returncode:fn.rename(fn.with_suffix('.failed'))
