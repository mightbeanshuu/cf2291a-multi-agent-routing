#!/usr/bin/env python3
# an.py TAGS BASE [EXCL] : pooled paired % vs BASE over raw.csv rows of TAGS (comma list); per arm mean/se over copies; EXCL = comma copies to drop
import sys,csv,collections,statistics as st,math
tags=sys.argv[1].split(',');base=sys.argv[2];ex=set(sys.argv[3].split(',')) if len(sys.argv)>3 else set()
R=collections.defaultdict(dict)
for row in csv.reader(open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/mask2/raw.csv')):
    t,b,i,r,v=row[0],' '.join(row[1:-3]),row[-3],row[-2],row[-1]
    if t in tags and i not in ex: R[(b,i)][(t,int(r))]=float(v)
arms=sorted({b for b,_ in R});insts=sorted({i for _,i in R})
for b in arms:
    if b==base:continue
    pc=[];nn=0
    for i in insts:
        k=set(R[(b,i)])&set(R[(base,i)])
        if not k:continue
        nn=len(k);pc.append(st.mean(100*(R[(b,i)][x]/R[(base,i)][x]-1) for x in k))
    if len(pc)<2:continue
    print('%-40s n_copies %2d reps %2d mean %+.3f %% se %.3f wins %d/%d'%(b,len(pc),nn,st.mean(pc),st.stdev(pc)/math.sqrt(len(pc)),sum(x>0 for x in pc),len(pc)))
