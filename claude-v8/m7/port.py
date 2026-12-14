#!/usr/bin/env python3
"""port.py OLD.cpp NEW.cpp TARGET.cpp OUT.cpp : replay the line diff OLD->NEW onto TARGET, matching old blocks whitespace-insensitively
(TARGET is the un-shortened release, which has the same statements as OLD but different line breaks)."""
import sys,difflib,re
old=[l for l in open(sys.argv[1]).read().split('\n') if l.strip()];new=[l for l in open(sys.argv[2]).read().split('\n') if l.strip()]
t=open(sys.argv[3]).read()
def strip(x):return re.sub(r'\s+','',x)
def find(blk,t):
    # all matches of the whitespace-free block in the whitespace-free target, as (start,end) spans of t
    idx=[i for i,ch in enumerate(t) if not ch.isspace()];T=''.join(t[i] for i in idx);b=strip(''.join(blk));out=[];p=T.find(b)
    while p>=0:
        out.append((idx[p],idx[p+len(b)-1]+1));p=T.find(b,p+1)
    return out
sm=difflib.SequenceMatcher(None,old,new,autojunk=False);ok=0;bad=[]
ops=[o for o in sm.get_opcodes() if o[0]!='equal']
for tag,i1,i2,j1,j2 in reversed(ops):
    # widen with context until the old block is unique in the target
    a,b=i1,i2;c,d=j1,j2;done=False
    for w in range(0,6):
        a2=max(0,i1-w);b2=min(len(old),i2+(w if tag!='insert' or w>0 else 0))
        if tag=='insert' and w==0:continue
        blk=old[a2:b2];nb=new[j1-(i1-a2):j2+(b2-i2)]
        if not blk:continue
        ms=find(blk,t)
        if len(ms)==1:
            m=ms[0];t=t[:m[0]]+'\n'+'\n'.join(nb)+'\n'+t[m[1]:];done=True;break
        if len(ms)>1:continue
    if done:ok+=1
    else:bad.append((tag,i1,i2,j1,j2))
open(sys.argv[4],'w').write(t)
print('hunks',len(ops),'applied',ok,'failed',len(bad))
for tag,i1,i2,j1,j2 in bad:
    print('--- FAILED',tag,'old lines',i1,i2);print('\n'.join(l[:160] for l in old[i1:i2][:4]));print('+++');print('\n'.join(l[:160] for l in new[j1:j2][:4]))
