#!/usr/bin/env python3
"""ab15.py TAG SEEDS BIN_A BIN_B [FAMILIES] : paired A/B at judge-equivalent time (ROUTE_SECONDS=1.85, release convention).
Every (copy, seed) runs both arms back to back in one job (shared load); NJ (env, default 4) jobs in parallel.
Appends raw lines 'TAG fam inst seed arm points rssMB secs' to v15/ab_raw.txt, prints mean % (B vs A) per family with se."""
import sys,os,subprocess,concurrent.futures as cf,statistics as st,math,re,random
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';V=ROOT+'/claude-v8/v15'
SC=ROOT+'/bin/local_scorer';OUT='/private/tmp/claude-501/s/849706899537/scratchpad/v15/ab'
os.makedirs(OUT,exist_ok=True)
b3=ROOT+'/claude-v8/speed/b3/inst/';g2=ROOT+'/claude-v8/gap2/inst/';fc=ROOT+'/claude-v8/faith/cl/'
FAM={'dense_H':[b3+x+'.in' for x in 'f02 f05 f12 f18 f25 mt03 mt15'.split()],
     'sparse':[g2+'gs10a.in',g2+'gs23a.in',g2+'s10a.in',g2+'e23.in'],
     'clustered':[fc+'f6_1.in',fc+'f19_1.in'],
     'planted':[g2+'a09_2.in',g2+'a22_2.in'],
     'corr13':[g2+'h13a.in'],
     'small':[g2+'f07.in',g2+'f20.in'],
     'dense_D':[b3+x+'.in' for x in 'af01 af04 af08 af11 af14 af16 af21'.split()]}
tag,seeds,A,B=sys.argv[1],[int(x) for x in sys.argv[2].split(',')],sys.argv[3],sys.argv[4]
fams=sys.argv[5].split(',') if len(sys.argv)>5 else ['dense_H','sparse','clustered','planted','corr13','small']
SECS=os.environ.get('SECS','1.85')
def one(binp,inst,seed):
    o='%s/%s_%s_%s_%d.out'%(OUT,tag,os.path.basename(binp),os.path.basename(inst)[:-3],seed)
    env=dict(os.environ,ROUTE_SECONDS=SECS,ROUTE_SEED=str(seed))
    r=subprocess.run(['/usr/bin/time','-l',binp],stdin=open(inst),stdout=open(o,'w'),stderr=subprocess.PIPE,env=env,text=True)
    rss=int(re.search(r'(\d+)\s+maximum resident',r.stderr).group(1))/1048576;secs=float(re.search(r'([\d.]+) real',r.stderr).group(1))
    p=subprocess.run([SC,inst,o],capture_output=True,text=True).stdout
    m=re.search(r'points:\s*([\d.eE+-]+)',p);pts=float(m.group(1)) if m else -1.0
    return pts,rss,secs
def job(fam,inst,seed,flip):
    arms=[('A',A),('B',B)];arms=arms[::-1] if flip else arms
    res={}
    for nm,b in arms:res[nm]=one(b,inst,seed)
    return fam,inst,seed,res
jobs=[(f,i,s,(s+k)%2==1) for s in seeds for f in fams for k,i in enumerate(FAM[f])]
random.Random(1).shuffle(jobs)
rows=[]
with cf.ThreadPoolExecutor(int(os.environ.get('NJ','4'))) as ex, open(V+'/ab_raw.txt','a') as raw:
    for fam,inst,seed,res in ex.map(lambda j:job(*j),jobs):
        for nm in 'AB':raw.write('%s %s %s %d %s %.6f %.1f %.2f\n'%(tag,fam,os.path.basename(inst)[:-3],seed,nm,*res[nm]));raw.flush()
        rows.append((fam,os.path.basename(inst)[:-3],seed,res))
print('== %s seeds=%s A=%s B=%s ROUTE_SECONDS=%s'%(tag,sys.argv[2],os.path.basename(A),os.path.basename(B),SECS))
tot=[]
bad=[(f,i,s) for f,i,s,r in rows if r['A'][0]<=0 or r['B'][0]<=0]
if bad:print('INVALID/zero outputs:',bad)
for fam in fams:
    # per-copy mean % over seeds, then mean/se over copies; also se over all (copy,seed) pairs
    per={}
    for f,i,s,r in rows:
        if f==fam and r['A'][0]>0:per.setdefault(i,[]).append(100*(r['B'][0]/r['A'][0]-1))
    allv=[v for l in per.values() for v in l];tot+=allv
    cm=[st.mean(l) for l in per.values()]
    se=st.stdev(allv)/math.sqrt(len(allv)) if len(allv)>1 else 0
    rssA=max(r['A'][1] for f,i,s,r in rows if f==fam);rssB=max(r['B'][1] for f,i,s,r in rows if f==fam)
    print('%-10s n=%3d mean %+.3f %% se %.3f | per copy %s | peak RSS A %.0f B %.0f MB'%(fam,len(allv),st.mean(allv),se,' '.join('%s:%+.3f'%(i,m) for i,m in zip(per,cm)),rssA,rssB))
print('ALL       n=%3d mean %+.3f %% se %.3f'%(len(tot),st.mean(tot),st.stdev(tot)/math.sqrt(len(tot))))
