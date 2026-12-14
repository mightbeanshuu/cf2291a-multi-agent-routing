import re,sys
src=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/releases/v14s4/submission.cpp').read().split('\n')
ins=open('rel/insmin3.h').read()
out=['// v14i1: v14s4 + pathFam insertion start + anneal']
for L in src[1:]:
    t=L.strip()
    if t.startswith('//') or not t: continue
    assert '//' not in L or '"' in L, L[:80]
    out.append(L)
s='\n'.join(out)
# stderr diag shorten
a=s.index('cerr<<"{\\"valid\\":"');b=s.index('\n',a)
s=s[:a]+'cerr<<"{\\"valid\\":"<<(valid?"true":"false")<<",\\"score\\":"<<score(bestE)<<",\\"seconds\\":"<<elapsed()<<"}\\n";'+s[b:]
s=s.replace('typedef unsigned long long ull;\n',ins+'typedef unsigned long long ull;\n',1)
anchor='if(n>22&&!corrFam&&!(getenv("ROUTE_FB")'
blk=r'''bool insOk=0;if(pathFam&&n>22&&!getenv("ROUTE_NOINS")){VD Si(n*n),Ri(n*n);FR(a,0,n)FR(b,0,n){Si[a*n+b]=S[a][b];Ri[a*n+b]=R[a][b];}
const double i0=elapsed(),iE=i0+min(.6,.13*limit),lm[]={1,1.6,2.5,.7,4,1.25,3.2,2};double Ge=.92*100*(n-1);VI ib,ps(n);Eval ie;
for(int rd=0;elapsed()<iE;rd++){for(int md=0;md<2&&elapsed()<iE;md++){VI c=insB(n,B,Q,o.data(),pin.data(),Si.data(),Ri.data(),in,out,l.data(),r.data(),md,lm[rd%8],Ge);if((int)c.size()!=n)continue;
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
open(sys.argv[1],'w').write(s)
print(len(s.encode()))
