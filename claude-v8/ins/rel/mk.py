import re,sys
src=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/releases/v14s4/submission.cpp').read().split('\n')
ins=open('rel/insmin.h').read()
out=['// v14i1: v14s4 + clustered/path family (pathFam): beam replaced by best-regret insertion start (exact token deltas, exact EDF window check) + anneal']
defined=set();i=1
while i<len(src):
    L=src[i]
    if L.startswith('//'): i+=1;continue
    m=re.match(r'#ifndef (\w+)$',L)
    if m:
        j=i+1;blk=[]
        while src[j]!='#endif': blk.append(src[j]);j+=1
        if all(b.startswith('#define ') for b in blk):
            for b in blk:
                nm=b.split()[1]
                if nm not in defined: defined.add(nm);out.append(b)
            i=j+1;continue
    m=re.match(r'#define (\w+)[ (]',L)
    if m: defined.add(m.group(1))
    out.append(L);i+=1
s='\n'.join(out)
# stderr diag shorten
a=s.index('cerr<<"{\\"valid\\":"');b=s.index('\n',a)
s=s[:a]+'cerr<<"{\\"valid\\":"<<(valid?"true":"false")<<",\\"score\\":"<<score(bestE)<<",\\"seconds\\":"<<elapsed()<<"}\\n";'+s[b:]
s=s.replace('typedef unsigned long long ull;\n',ins+'typedef unsigned long long ull;\n',1)
anchor='if(n>22&&!corrFam&&!(getenv("ROUTE_FB")'
blk=r'''bool insOk=false;if(pathFam&&n>22&&!getenv("ROUTE_NOINS")){vector<double> Si((size_t)n*n),Ri(Si);for(int a=0;a<n;a++)for(int b=0;b<n;b++){Si[a*n+b]=S[a][b];Ri[a*n+b]=R[a][b];}
const double i0=elapsed(),iE=i0+min(.6,.13*limit),lm[]={1,1.6,2.5,.7,4,1.25,3.2,2};double Ge=.92*100*(n-1);vector<int> ib;Eval ie;
for(int rd=0;elapsed()<iE;rd++){for(int md=0;md<2&&elapsed()<iE;md++){vector<int> c=insB(n,B,Q,o.data(),pin.data(),Si.data(),Ri.data(),in,out,l.data(),r.data(),md,lm[rd%8],Ge);if((int)c.size()!=n)continue;
vector<int> ps(n);for(int k=0;k<n;k++)ps[c[k]]=k;bool ok=1;for(int u=0;u<n;u++){if(ps[u]<l[u]||ps[u]>r[u])ok=0;for(int v:out[u])if(ps[u]>=ps[v])ok=0;}if(!ok)continue;
Eval z=eval(c);if(z.c>B)continue;if(!insOk||score(z)>score(ie)){ib=c;ie=z;insOk=1;Ge=z.g;}}if(!rd&&2*elapsed()-i0>iE+.3)break;}
if(insOk){best=ib;bestE=ie;found=true;}}
'''
assert anchor in s
s=s.replace(anchor,blk+'if(!insOk&&n>22&&!corrFam&&!(getenv("ROUTE_FB")',1)
a2='if((pathFam||spNew)&&!getenv("ROUTE_FINISH_SECONDS"))finishReserve=.6;'
assert a2 in s
s=s.replace(a2,a2+'if(insOk)finishReserve=1.2;',1)
ls=s.split('\n');o=[ls[0]]
for L in ls[1:]:
    pv=o[-1]
    if L.startswith('#') or pv.startswith('#') or pv.startswith('//'): o.append(L);continue
    sep='' if (pv[-1:] in ';{}),' or L[:1] in '{}();,') else ' '
    o[-1]=pv+sep+L
s='\n'.join(o)+'\n'
open(sys.argv[1],'w').write(s)
print(len(s.encode()))
