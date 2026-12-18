#!/usr/bin/env python3
# ab.py TAG REPS BIN0[,ENV=V..] BIN1 ... (bins relative to claude-v8/pred) paired over SET (sparse=14 copies, dense=8); SECS default 1.85; SEED0 offset
# env NJ parallel jobs (default 4), SECS/CLK override. Every run is independent (no shared baseline): all arms run each (inst,rep), interleaved.
import sys,subprocess,os,concurrent.futures as cf,statistics as st,math,random
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
D=ROOT+'/claude-v8/sparse3'; SP='/private/tmp/claude-501/s/849706899537/scratchpad/sp3/runs'
SPARSE='benchmarks/mirror7/t10 benchmarks/mirror7/t23 benchmarks/ms7e/t10_e1 benchmarks/ms7e/t10_e2 benchmarks/ms7e/t23_e1 benchmarks/ms7e/t23_e2 benchmarks/lp16/s10a benchmarks/lp16/s10b benchmarks/lp16/s23a benchmarks/lp16/s23b claude-v8/sp2/gs10a_.05 claude-v8/sp2/gs23a_.05 claude-v8/gap2/inst/gs10a claude-v8/gap2/inst/gs23a'.split()
DENSE='claude-v8/allf/f01 claude-v8/allf/f02 claude-v8/allf/f14 claude-v8/allf/f18 claude-v8/allf/f21 claude-v8/allf/f25 benchmarks/mirror9/t03 benchmarks/mirror9/t15'.split()
SET=os.environ.get('SET','sparse'); insts={'sparse':SPARSE,'dense':DENSE,'both':SPARSE+DENSE}[SET]
if 'INSTS' in os.environ: insts=os.environ['INSTS'].split(',')
tag=sys.argv[1]; reps=int(sys.argv[2]); bins=sys.argv[3:]
NJ=int(os.environ.get('NJ','4')); SECS=os.environ.get('SECS','1.85'); CLK=os.environ.get('CLK','2.55')
def run(bi,i,r):
    parts=bins[bi].split(','); exe=parts[0] if parts[0].startswith('/') else ROOT+'/claude-v8/pred/'+parts[0]
    env=dict(os.environ); env['ROUTE_SECONDS']=SECS; env['ROUTE_CLOCK']=CLK; env['ROUTE_SEED']=str(r+1+int(os.environ.get('SEED0','0')))
    for p in parts[1:]:
        k,v=p.split('=',1); env[k]=v
    out=SP+'/%s_%d_%s_%d.out'%(tag,bi,i.replace('/','_'),r); ip=ROOT+'/'+i+'.in'
    with open(ip) as fi, open(out,'w') as fo: subprocess.run([exe],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL,env=env)
    sc=subprocess.run([ROOT+'/bin/local_scorer',ip,out],capture_output=True,text=True).stdout
    for line in sc.split('\n'):
        if line.startswith('points:'): return float(line.split()[1])
    return float('nan')
jobs=[]
for r in range(reps):
    for i in insts:
        o=list(range(len(bins))); random.shuffle(o); jobs+= [(b,i,r) for b in o]
res={}
with cf.ThreadPoolExecutor(NJ) as ex:
    fut={ex.submit(run,*j):j for j in jobs}
    for f in cf.as_completed(fut): res[fut[f]]=f.result()
rw=open(D+'/raw.csv','a')
for (b,i,r),v in sorted(res.items()): rw.write('%s,%s,%s,%d,%.10f\n'%(tag,bins[b],i.split('/')[-1],r+int(os.environ.get('SEED0','0')),v))
rw.close()
log=open(D+'/results.txt','a')
def P(*a):
    s=' '.join(str(x) for x in a); print(s); log.write(s+'\n'); log.flush()
P('=== %s reps=%d set=%s secs=%s clk=%s'%(tag,reps,SET,SECS,CLK))
for k,b in enumerate(bins): P('  B%d = %s'%(k,b))
for i in insts:
    P('  %-12s'%i.split('/')[-1],' '.join('%.4f'%st.mean(res[(b,i,r)] for r in range(reps)) for b in range(len(bins))))
for b in range(1,len(bins)):
    pc=[st.mean(100*(res[(b,i,r)]/res[(0,i,r)]-1) for r in range(reps)) for i in insts]
    se=st.stdev(pc)/math.sqrt(len(pc)) if len(pc)>1 else float('nan')
    P('  B%d vs B0: mean %+.3f %% se(copy) %.3f  min %+.2f max %+.2f  wins %d/%d'%(b,st.mean(pc),se,min(pc),max(pc),sum(x>0 for x in pc),len(pc)))
