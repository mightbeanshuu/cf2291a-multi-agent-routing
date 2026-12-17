#!/usr/bin/env python3
# famsplit.py TAG REPS NB  -- recompute per-family paired stats from the run outputs of ab.py (scratchpad runs dir)
import sys,glob,os,re,subprocess,statistics as st,math
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; SP='/private/tmp/claude-501/s/849706899537/scratchpad/runs'
tag,reps,nb=sys.argv[1],int(sys.argv[2]),int(sys.argv[3])
cache={}
def sc(ip,out):
    r=subprocess.run([ROOT+'/bin/local_scorer',ip,out],capture_output=True,text=True).stdout
    for l in r.split('\n'):
        if l.startswith('points:'): return float(l.split()[1])
    return float('nan')
insts=sorted(set(re.sub(r'^%s_\d+_(.*)_\d+\.out$'%re.escape(tag),r'\1',os.path.basename(f)) for f in glob.glob(SP+'/%s_*.out'%tag)))
res={}
for i in insts:
    ip=ROOT+'/'+i.replace('claude-v8_allf_','claude-v8/allf/').replace('benchmarks_mirror9_','benchmarks/mirror9/').replace('claude-v8_faith_copies_','claude-v8/faith/copies/')+'.in'
    for b in range(nb):
        for r in range(reps): res[(b,i,r)]=sc(ip,SP+'/%s_%d_%s_%d.out'%(tag,b,i,r))
fams={'planted':[i for i in insts if '_a09' in i or '_a22' in i]}; fams['dense']=[i for i in insts if i not in fams['planted']]
for fn,fi in fams.items():
    if not fi: continue
    for b in range(1,nb):
        pc=[st.mean(100*(res[(b,i,r)]/res[(0,i,r)]-1) for r in range(reps)) for i in fi]
        se=st.stdev(pc)/math.sqrt(len(pc)) if len(pc)>1 else float('nan')
        print('%-8s B%d vs B0: mean %+.3f %% se %.3f wins %d/%d'%(fn,b,st.mean(pc),se,sum(x>0 for x in pc),len(pc)))
