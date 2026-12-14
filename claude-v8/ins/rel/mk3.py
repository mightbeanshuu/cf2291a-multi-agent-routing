import re,sys
src=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/releases/v14s4/submission.cpp').read().split('\n')
ins=open('rel/insmin4.h').read()
out=['// v14i1: v14s4 + pathFam insertion start + anneal']
import re
src2=[];cur=set();i=0
while i<len(src):
    mm=re.match(r'#ifndef (\w+)$',src[i])
    if mm and mm.group(1) in cur:
        j=i
        while src[j]!='#endif': j+=1
        if all(b.startswith('#define ') and b.split()[1] in cur for b in src[i+1:j]): i=j+1;continue
    mm=re.match(r'#define (\w+)',src[i])
    if mm: cur.add(mm.group(1))
    src2.append(src[i]);i+=1
src=src2
for L in src[1:]:
    t=L.strip()
    if t.startswith('//') or not t: continue
    assert '//' not in L or '"' in L, L[:80]
    out.append(L)
s='\n'.join(out)
s=re.sub(r'getenv\("ROUTE_(\w+)"\)\?atoi\(getenv\("ROUTE_\1"\)\):(\([^()]*\)|[\w.]+)',r'ORENV(\1,\2)',s)
s=re.sub(r'getenv\("ROUTE_(\w+)"\)\?atof\(getenv\("ROUTE_\1"\)\):(\([^()]*\)|[\w.]+)',r'OFENV(\1,\2)',s)
s=s.replace('#define ORENV(name,def) (getenv("ROUTE_" #name)?atoi(getenv("ROUTE_" #name)):def)','#define ORENV(name,def) (getenv("ROUTE_" #name)?atoi(getenv("ROUTE_" #name)):def)\n#define OFENV(name,def) (getenv("ROUTE_" #name)?atof(getenv("ROUTE_" #name)):def)',1)
# stderr diag shorten
a=s.index('cerr<<"{\\"valid\\":"');b=s.index('\n',a)
s=s[:a]+'cerr<<"{\\"valid\\":"<<(valid?"true":"false")<<",\\"score\\":"<<score(bestE)<<",\\"seconds\\":"<<elapsed()<<"}\\n";'+s[b:]
s=s.replace('typedef unsigned long long ull;\n',ins+'typedef unsigned long long ull;\n',1)
anchor='if(n>22&&!corrFam&&!(getenv("ROUTE_FB")'
blk=r'''bool insOk=0;if(pathFam&&n>22&&!getenv("ROUTE_NOINS")){
const double i0=elapsed(),iE=i0+min(.6,.13*limit),lm[]={1,1.6,2.5,.7,4,1.25,3.2,2};double Ge=.92*100*(n-1);VI ib,ps(n);Eval ie;
for(int rd=0;elapsed()<iE;rd++){for(int md=0;md<2&&elapsed()<iE;md++){VI c=insB(n,B,Q,o.data(),pin.data(),S,R,in,out,l.data(),r.data(),md,lm[rd%8],Ge);if((int)c.size()!=n)continue;
FR(k,0,n)ps[c[k]]=k;bool ok=1;FR(u,0,n){ok&=ps[u]>=l[u]&&ps[u]<=r[u];for(int v:out[u])ok&=ps[u]<ps[v];}if(!ok)continue;
Eval z=eval(c);if(z.c<=B&&(!insOk||score(z)>score(ie))){ib=c;ie=z;insOk=1;Ge=z.g;}}if(!rd&&2*elapsed()-i0>iE+.3)break;}
if(insOk){best=ib;bestE=ie;found=true;}}
'''
assert anchor in s
s=s.replace(anchor,blk+'if(!insOk&&n>22&&!corrFam&&!(getenv("ROUTE_FB")',1)
a2='if((pathFam||spNew)&&!getenv("ROUTE_FINISH_SECONDS"))finishReserve=.6;'
assert a2 in s
s=s.replace(a2,a2+'if(insOk)finishReserve=1.2;',1)
s=s.rstrip('\n')+'\n'
for st in ['chTrials++;','rvTrials++;','rvAcc++;','orTrials++;','orAcc++;','beamPasses++;','beamTrials++;','beamGains++;','updates++;','nnwBuilt++;','gSaScore=score(bestE);','fbScore=max(fbScore,score(z));','fbUsed=1;','fbSecUsed=elapsed()-fb0;','fbWUsed=Wm;','fbWon=1;','fbWallDiag=fbLam>1?2:1;','double constructionScore=score(bestE);','double initial=score(cur);','gFlat=1;','static int cbUsed=0;static double cbScore=0;','static long long nnwBuilt=0;']:
    k=0
    while True:
        k=s.find(st,k)
        if k<0: break
        pv=s[k-1]
        assert pv in ';{}\n', (st,s[k-30:k+len(st)])
        s=s[:k]+s[k+len(st):]
for a,b in [('static long long orTrials=0,orAcc=0;static double gSaScore=0,gSpread=0;static int gFlat=0;static long long rvTrials=0,rvAcc=0,chTrials=0;','static double gSpread=0;'),
 ('int fbUsed=0;double fbScore=0,fbSecUsed=0;int fbWUsed=0;',''),('int fbWon=0,fbWallDiag=0;',''),(',updates=0,beamPasses=0,beamTrials=0,beamGains=0;',';')]:
    assert s.count(a)==1,a
    s=s.replace(a,b)
open(sys.argv[1],'w').write(s)
print(len(s.encode()))
