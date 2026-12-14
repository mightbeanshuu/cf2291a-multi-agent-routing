# build.py SRC(v14a1-style) OUT NAME [NOTE] : v14Lb packaging (clustered gate + hbLS from claude-v8/ls/lsfn_b.h), minify + macro compress
import sys,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from minify import minify
from macro2 import compress
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
srcf,outp,name=sys.argv[1],sys.argv[2],sys.argv[3];note=sys.argv[4] if len(sys.argv)>4 else ''
src=open(srcf).read();th='.3'
fn=open(R+'/claude-v8/clu2/rel_d.h').read()
first='// %s: v14Lb (v14a1 + clustered gate, heat-bath LS) + beam speedups + clu2 annealer (v14Ca)%s'%(name,note)
L=src.split('\n');src=src.replace(L[0],first,1)
assert src.count('int main(){')==1
src=src.replace('int main(){',fn+'int main(){',1)
anchor='struct Eval{ll c=0;double g=0,e=0;};'
assert src.count(anchor)==1
gate='''if(n>40&&!getenv("ROUTE_NOLS")){double a1=0,a2=0,a3=0,a4=0,a5=0,np=double(n)*(n-1);for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){double x=S[a][b],y=S[b][a];a1+=x;a2+=y;a3+=x*x;a4+=y*y;a5+=x*y;}
double vx=a3/np-(a1/np)*(a1/np),vy=a4/np-(a2/np)*(a2/np);if(vx>1e-9&&vy>1e-9&&(a5/np-(a1/np)*(a2/np))/sqrt(vx*vy)>%s){
vector<int> hb=hbLS(n,L,B,Q,o,pin,pout,S,R,out,in,l,r,elapsed,limit-.02,getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):2291ULL,p);
if(!hb.empty()){string s;for(int k=0;k<n;k++){s+=to_string(hb[k]+1);s+=(k+1==n?'\\n':' ');}fputs(s.c_str(),stdout);return 0;}}}
'''%th
src=src.replace(anchor,gate+anchor,1)
open(outp+'.pre.cpp','w').write(src)
m=compress(minify(src))
open(outp,'w').write(m);print('size',len(m.encode()))
