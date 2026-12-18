#!/usr/bin/env python3
# shrink.py IN OUT STAGE : byte cuts for the release (no behaviour change).
#  stage 1: inline object-like #defines used exactly once (exact body text, as the preprocessor does), drop unused ones.
#  stage 2: + remove write-only diagnostics (SA counters, FBStat/stat, totalProps/deadCount, constant flags fbDag/fbHR/fbSelA/fbInc).
import sys,re
src=open(sys.argv[1]).read();stage=int(sys.argv[3])
def rep(a,b,c=1):
    global src
    assert src.count(a)==c,(a[:90],src.count(a)); src=src.replace(a,b)
def inline_once():
    global src
    changed=True
    while changed:
        changed=False
        for m in re.finditer(r'^#define ([A-Za-z_][A-Za-z_0-9]*) (.*)$',src,re.M):
            name,body=m.group(1),m.group(2).strip()
            if name in('FBGP','FBEMIT') or name.startswith('X'):continue
            uses=[u for u in re.finditer(r'\b%s\b'%name,src) if u.start()!=m.start(1)]
            if len(uses)>1:continue
            line=m.group(0)+'\n'
            if len(uses)==1:
                u=uses[0];pre=src[u.start()-1];post=src[u.end()]
                b=body
                if b[0] in '+-' and pre in '+-' or (b[0].isalnum() or b[0] in '._') and (pre.isalnum() or pre in '._'):b=' '+b
                if (b[-1].isalnum() or b[-1] in '._') and (post.isalnum() or post in '._'):b=b+' '
                src=src[:u.start()]+b+src[u.end():]
            src=src.replace(line,'',1);changed=True;break
inline_once()
if stage>=2:
    rep('static long long orTrials=0,orAcc=0;static double gSaScore=0,gSpread=0;static int gFlat=0;static long long rvTrials=0,rvAcc=0,chTrials=0;\n','static double gSpread=0;static int gFlat=0;\n')
    for a in ['orTrials++;','orAcc++;','rvTrials++;','rvAcc++;','chTrials++;','nnwBuilt++;']:rep(a,'')
    rep('static long long nnwBuilt=0;\n','')
    rep('gSaScore=score(bestE);','')
    rep('struct FBStat{double bestObj=-1e300;int steps=0;long long props=0;int dead=0;};','')
    rep(',FBStat*stat=nullptr){','){')
    rep('if(stat){stat->bestObj=bo;stat->steps=n;stat->props=totalProps;stat->dead=deadCount;}','')
    rep('long long totalProps=0;int deadCount=0;','')
    rep('totalProps+=P;','')
    rep('deadCount++;','')
    rep('static bool fbDag=true;','');rep('if(fbDag&&I.preds)','if(I.preds)')
    rep('static double fbHR=0,fbHG=0;','static double fbHG=0;');rep('const bool hardH=fbHR==0&&(','const bool hardH=(')
    rep('static int fbSelA=1;','')
    i=src.index('nxt.clear();if(fbSelA){');j=src.index('}',i+len('nxt.clear();if(fbSelA){'))
    src=src[:i]+'nxt.clear();'+src[i+len('nxt.clear();if(fbSelA){'):j]+src[j+1:]
    rep('static int fbInc=1,fbAG=32;','static int fbAG=32;');rep('const bool inc=useH&&hardH&&fbInc;','const bool inc=useH&&hardH;')
    rep('int fbWon=0,fbWallDiag=0;','');rep('fbWon=1;','');rep('fbWallDiag=fbLam>1?2:1;','')
open(sys.argv[2],'w').write(src)
