#!/usr/bin/env python3
# run.py TAG BIN [seeds=1,2] [tests=all] : runs BIN (ROUTE_CLOCK=2.55) on precedence family, 2 procs; writes res_TAG.txt "inst seed score"; keeps orders in out/TAG/
import sys, os, subprocess, glob, concurrent.futures as cf
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; D=R+'/claude-v8/prec'
tag,binp=sys.argv[1],sys.argv[2]
seeds=sys.argv[3].split(',') if len(sys.argv)>3 else ['1','2']
insts=[R+'/benchmarks/mirror7/t%s.in'%t for t in ['05','08','12','18','21','25']]+sorted(glob.glob(R+'/claude-v8/retune/inst/m*.in'))
if len(sys.argv)>4: insts=[i for i in insts if any(os.path.basename(i).startswith(x) for x in sys.argv[4].split(','))]
os.makedirs(D+'/out/'+tag,exist_ok=True)
def one(i,s):
    env=dict(os.environ); env['ROUTE_CLOCK']=os.environ.get('CLK','2.55'); env['ROUTE_SEED']=s
    nm=os.path.basename(i)[:-3]; o='%s/out/%s/%s_%s.out'%(D,tag,nm,s)
    if os.environ.get('REV'):
        ri=D+'/inst/r_'+os.path.basename(i)
        subprocess.run(binp+' < %s > %s.r'%(ri,o),shell=True,env=env,stderr=subprocess.DEVNULL)
        x=open(o+'.r').read().split(); os.remove(o+'.r'); open(o,'w').write(' '.join(reversed(x))+'\n')
    else:
        subprocess.run(binp+' < %s > %s'%(i,o),shell=True,env=env,stderr=subprocess.DEVNULL)
    sc=subprocess.run([R+'/bin/local_scorer',i,o],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    try: v=float(sc.split()[-1])
    except: v=0.0
    return nm,s,v
jobs=[(i,s) for i in insts for s in seeds]
with cf.ThreadPoolExecutor(2) as ex:
    res=list(ex.map(lambda a: one(*a), jobs))
with open(D+'/res_'+tag+'.txt','w') as f:
    for nm,s,v in res: f.write('%s %s %.6f\n'%(nm,s,v))
print('done',tag,len(res))
